// src/f4staging/f4blk_141cf0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141cfc080
namespace f4m_141cfc080 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_141cfc0e0(void*);

void FUN_141cfc080()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 88, 0, 0);
    if (result != 0) {
        FUN_141cfc0e0(result);
    }
}
}   // namespace f4m_141cfc080

// @f4 0x141cfc0e0
namespace f4m_141cfc0e0 {
// BSParentVelocityModifier::BSParentVelocityModifier  // src: PDB 1.10.155
// Constructs a parent velocity modifier with zeroed history.

extern const unsigned char DAT_142e33f08[];     // BSParentVelocityModifier vftable  // src: PDB 1.10.155

void FUN_141c65180(void* object);               // NiPSysModifier::NiPSysModifier  // src: PDB 1.10.155

struct NiPoint3                                 // src: PDB 1.10.155
{
    float x;
    float y;
    float z;
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern const NiPoint3 DAT_145c08da0;            // NiPoint3::ZERO  // src: PDB 1.10.155

struct BSParentVelocityModifier                 // src: PDB 1.10.155
{
    const void* vftable;        // 0x00
    char pad_08[0x10];          // 0x08
    int m_uiOrder;              // 0x18
    char pad_1c[0x14];          // 0x1c
    float fLastTimeDelta;       // 0x30
    float fTimeLast;            // 0x34
    float fDamping;             // 0x38
    NiPoint3 pntLast;           // 0x3c
    NiPoint3 velLast;           // 0x48
};

BSParentVelocityModifier* FUN_141cfc0e0(BSParentVelocityModifier* self)
{
    FUN_141c65180(self);
    self->m_uiOrder = 3000;
    self->vftable = DAT_142e33f08;
    self->pntLast = DAT_145c08da0;
    self->velLast = DAT_145c08da0;
    *reinterpret_cast<__int64*>(&self->fTimeLast) = 0;
    self->fLastTimeDelta = 0.0f;
    return self;
}
}   // namespace f4m_141cfc0e0

// @f4 0x141cfc170
namespace f4m_141cfc170 {
// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
	BSFixedString(const char* string) throw();
	~BSFixedString() throw();

	const char* data;
};

// Stand-in for NiPSysModifier (src: RTTI); its constructor is FUN_141c651d0.
class NiPSysModifier_FUN_141c651d0
{
public:
	NiPSysModifier_FUN_141c651d0(const BSFixedString& name, uint32_t order) throw();
	virtual ~NiPSysModifier_FUN_141c651d0();

	char pad08[0x30 - 0x8];
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

#pragma pack(push, 4)
// src: RTTI (class name)
class BSParentVelocityModifier : public NiPSysModifier_FUN_141c651d0
{
public:
	BSParentVelocityModifier(const char* name) throw();
	virtual ~BSParentVelocityModifier();

	uint32_t damping;		// 0x30
	uint64_t pad34;			// 0x34 (packed)
	float a[3];				// 0x3c
	float b[3];				// 0x48
};
#pragma pack(pop)

BSParentVelocityModifier::BSParentVelocityModifier(const char* name) throw()
	: NiPSysModifier_FUN_141c651d0(BSFixedString(name), 3000)
{
	a[0] = DAT_145c08da0;
	a[1] = DAT_145c08da4;
	a[2] = DAT_145c08da8;
	b[0] = DAT_145c08da0;
	b[1] = DAT_145c08da4;
	b[2] = DAT_145c08da8;
	pad34 = 0;
	damping = 0;
}
}   // namespace f4m_141cfc170

// @f4 0x141cfc470
namespace f4m_141cfc470 {
// FUN_141cfc470: 144 bytes, BSParentVelocityModifier, virtual function slot 41.
// Real name (PC_PDB_2019): BSParentVelocityModifier::Initialize
// Declaration: virtual void BSParentVelocityModifier::Initialize(NiPSysData* apData, unsigned short aiNewParticle, NiPoint3* apVerts)
// Decorated: ?Initialize@BSParentVelocityModifier@@UEAAXPEAVNiPSysData@@GPEAVNiPoint3@@@Z
// Original source file: BSMain/BSParentVelocityModifier.cpp
// Tag it: // src: PC_PDB_2019 0x141cfc470   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141cfc470` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x141cfc470

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3& operator+=(const NiPoint3& pt) { x += pt.x; y += pt.y; z += pt.z; return *this; }
    NiPoint3& operator-=(const NiPoint3& pt) { x -= pt.x; y -= pt.y; z -= pt.z; return *this; }
};

class __declspec(align(16)) NiParticleInfo
{
public:
    NiPoint3 m_kVelocity;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    unsigned short m_usGeneration;
    unsigned short m_usCode;
};

class NiPSysData
{
public:
    char pad[0x90];
    NiParticleInfo* m_pkParticleInfo;
};

class NiPSysSystem;

class NiPSysModifier
{
public:
    virtual ~NiPSysModifier();
    unsigned int m_uiRefCount;
    const char* m_kName;
    unsigned int m_uiOrder;
    NiPSysSystem* m_pkTarget;
    bool m_bActive;
};

class BSParentVelocityModifier : public NiPSysModifier
{
public:
    virtual void Initialize(NiPSysData* apData, unsigned short aiNewParticle, NiPoint3* apVerts);

    float fLastTimeDelta;
    float fTimeLast;
    float fDamping;
    NiPoint3 pntLast;
    NiPoint3 velLast;
};

void BSParentVelocityModifier::Initialize(NiPSysData* apData, unsigned short aiNewParticle, NiPoint3* apVerts)
{
    NiParticleInfo& kInfo = apData->m_pkParticleInfo[aiNewParticle];
    kInfo.m_kVelocity = velLast + kInfo.m_kVelocity;
    apVerts[aiNewParticle] -= velLast * fLastTimeDelta;
}
}   // namespace f4m_141cfc470

// @f4 0x141cfc510
namespace f4m_141cfc510 {
extern float DAT_145c08da0; // NiPoint3::ZERO
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// src: RTTI
class BSParentVelocityModifier
{
public:
    void FUN_141cfc510();

    uint8_t  unk00[0x3C];
    NiPoint3 velocity; // 0x3C
};

// Virtual slot 42: clears the stored parent velocity.
void BSParentVelocityModifier::FUN_141cfc510()
{
    velocity.x = DAT_145c08da0;
    velocity.y = DAT_145c08da4;
    velocity.z = DAT_145c08da8;
}
}   // namespace f4m_141cfc510

// @f4 0x141cfc540
namespace f4m_141cfc540 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_141cfc0e0(void*);

void FUN_141cfc540()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 88, 0, 0);
    if (result != 0) {
        FUN_141cfc0e0(result);
    }
}
}   // namespace f4m_141cfc540

// @f4 0x141cfc5a0
namespace f4m_141cfc5a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141cfc5a0(void* apArg1, int apArg2)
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
}   // namespace f4m_141cfc5a0

// @f4 0x141cfc600
namespace f4m_141cfc600 {
struct NiRTTI;
extern const NiRTTI DAT_14609bea8;

class BSParentVelocityModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSParentVelocityModifier::GetRTTI() const
{
    return &DAT_14609bea8;
}
}   // namespace f4m_141cfc600

// @f4 0x141cfc610
namespace f4m_141cfc610 {
// movss dword ptr [rcx + 0x38], xmm1. // src: reasoned name

void FUN_141cfc610(void* self, float a1)
{
    *(float*)((char*)self + 0x38) = a1;
}
}   // namespace f4m_141cfc610

// @f4 0x141cfc620
namespace f4m_141cfc620 {
class InvMarkerData {
    float zoom;
    uint16_t rotationX;
    uint16_t rotationY;
    uint16_t rotationZ;

public:
    uint16_t ClampRotation(float radians);
};

// src: PC_PDB_2019 0x141cfc620
uint16_t InvMarkerData::ClampRotation(float radians)
{
    const float fullTurn = 6.2831853071795864769f;
    while (!(radians >= 0.0f))
        radians += fullTurn;
    while (radians >= fullTurn)
        radians -= fullTurn;
    return static_cast<uint16_t>(radians * 1000.0f);
}
}   // namespace f4m_141cfc620

// @f4 0x141cfc660
namespace f4m_141cfc660 {
// A game object that caches an angle as a 16-bit milliradian count.
struct AngleStorage {
    uint32_t reserved;
    int16_t angle;  // offset 4
    void FUN_141cfc660(float radians);
};

void AngleStorage::FUN_141cfc660(float radians) {
    const float kFullTurn = 6.283185307179586f;  // 2*pi
    const float kUnitsPerRadian = 1000.0f;
    while (!(radians >= 0.0f))
        radians += kFullTurn;
    while (radians >= kFullTurn)
        radians -= kFullTurn;
    angle = static_cast<int16_t>(static_cast<int64_t>(radians * kUnitsPerRadian));
}
}   // namespace f4m_141cfc660

// @f4 0x141cfc6b0
namespace f4m_141cfc6b0 {
extern float DAT_14384f428; // two pi

// InvMarkerData  // src: PDB 1.10.155
struct InvMarkerData
{
    void SetYRot(float afRot);

    float    fScale; // 0x00
    uint16_t usXRot; // 0x04
    uint16_t usYRot; // 0x06
    uint16_t usZRot; // 0x08
};

// InvMarkerData::SetYRot  // src: PDB 1.10.155
void InvMarkerData::SetYRot(float afRot)
{
    const float twoPi = DAT_14384f428;
    while (!(afRot >= 0.0f))
        afRot += twoPi;
    while (afRot >= twoPi)
        afRot -= twoPi;
    usYRot = (uint16_t)(afRot * 1000.0f);
}
}   // namespace f4m_141cfc6b0

// @f4 0x141cfc700
namespace f4m_141cfc700 {
class InvMarkerData {
    float zoom;
    uint16_t rotationX;
    uint16_t rotationY;
    uint16_t rotationZ;

    uint16_t ClampRotation(float radians)
    {
        const float fullTurn = 6.2831853071795864769f;
        while (!(radians >= 0.0f))
            radians += fullTurn;
        while (radians >= fullTurn)
            radians -= fullTurn;
        return static_cast<uint16_t>(radians * 1000.0f);
    }

public:
    void SetZRot(float radians);
};

// src: PC_PDB_2019 0x141cfc700
void InvMarkerData::SetZRot(float radians)
{
    rotationZ = ClampRotation(radians);
}
}   // namespace f4m_141cfc700

// @f4 0x141cfc750
namespace f4m_141cfc750 {
// Stores a float value through the destination pointer.
void FUN_141cfc750(float* dst, float value)
{
    *dst = value;
}
}   // namespace f4m_141cfc750

// @f4 0x141cfc760
namespace f4m_141cfc760 {
class Stream_141cfc760
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual uint64_t Write(const void* data, uint32_t size);

    uint64_t position;      // 0x08
};

struct Context_141cfc760
{
    char pad[0x398];
    Stream_141cfc760* stream;   // 0x398
};

struct Record_141cfc760
{
    uint32_t a;     // 0x00
    uint16_t b;     // 0x04
    uint16_t c;     // 0x06
    uint16_t d;     // 0x08
};

void FUN_141cfc760(Record_141cfc760* record, Context_141cfc760* context)
{
    Stream_141cfc760* s = context->stream;
    s->position += s->Write(&record->b, 2);
    s = context->stream;
    s->position += s->Write(&record->c, 2);
    s = context->stream;
    s->position += s->Write(&record->d, 2);
    s = context->stream;
    s->position += s->Write(&record->a, 4);
}
}   // namespace f4m_141cfc760

// @f4 0x141cfc810
namespace f4m_141cfc810 {
// Binary input stream; Read returns the number of bytes read.
class InputStream_141cfc810
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual size_t Read(void* buffer, size_t size);   // 0x30

    uint64_t position;                                // 0x08
};

struct LoadStream_141cfc810
{
    char pad000[0x3A0];
    InputStream_141cfc810* input;                     // 0x3A0

    template <class T>
    void LoadBinary(T& value)
    {
        InputStream_141cfc810* stream = input;
        stream->position += stream->Read(&value, sizeof(T));
    }
};

struct Record_141cfc810
{
    uint32_t value;      // 0x00
    uint16_t first;      // 0x04
    uint16_t second;     // 0x06
    uint16_t third;      // 0x08
};

// Loads the record's fields from the stream (the three shorts first, then the value).
void FUN_141cfc810(Record_141cfc810* record, LoadStream_141cfc810* stream)
{
    stream->LoadBinary(record->first);
    stream->LoadBinary(record->second);
    stream->LoadBinary(record->third);
    stream->LoadBinary(record->value);
}
}   // namespace f4m_141cfc810

// @f4 0x141cfc8c0
namespace f4m_141cfc8c0 {
class BSInvMarker;

BSInvMarker* FUN_141cfc8c0(BSInvMarker* self)
{
    return self;
}
}   // namespace f4m_141cfc8c0

// @f4 0x141cfc8d0
namespace f4m_141cfc8d0 {
struct InvMarkerData
{
    float yaw; // +0x0
    uint16_t pitch; // +0x4
    uint16_t roll; // +0x6
    uint16_t zoom; // +0x8

    InvMarkerData(const InvMarkerData& other)
        : yaw(other.yaw), pitch(other.pitch), roll(other.roll), zoom(other.zoom)
    {
    }

    InvMarkerData& operator=(const InvMarkerData& other)
    {
        yaw = other.yaw;
        pitch = other.pitch;
        roll = other.roll;
        zoom = other.zoom;
        return *this;
    }
};

void FUN_141b963c0(void) throw();

void FUN_141cfc8d0(int64_t a1, int64_t a2)
{
    FUN_141b963c0();
    InvMarkerData data = *(InvMarkerData*)((uint8_t*)a1 + 0x18);
    *(InvMarkerData*)((uint8_t*)a2 + 0x18) = data;
}
}   // namespace f4m_141cfc8d0

// @f4 0x141cfc920
namespace f4m_141cfc920 {
// Byte source the stream reads from: slot 5 reads a block, position at 0x08.
class StreamReader_141cfc920 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint64_t unk28(void* buffer, uint64_t size);

    uint64_t field08;
};

class Stream_141cfc920 {
public:
    uint64_t unk000[115];
    StreamReader_141cfc920* reader;     // 0x398
};

static inline void ReadBytes_141cfc920(Stream_141cfc920* stream, void* buffer, uint64_t size)
{
    StreamReader_141cfc920* r = stream->reader;
    r->field08 += r->unk28(buffer, size);
}

struct Object_141cfc920 {
    uint8_t unk00[0x18];
    float unk18;
    uint16_t unk1c;
    uint16_t unk1e;
    uint16_t unk20;
};

extern float DAT_142c48d60;

struct Payload_141cfc920 {
    float value;
    uint16_t first;
    uint16_t second;
    uint16_t third;

    Payload_141cfc920() : value(DAT_142c48d60), first(0), second(0), third(0) {}
};

void FUN_141b96400(Object_141cfc920* self, Stream_141cfc920* stream);

void FUN_141cfc920(Object_141cfc920* self, Stream_141cfc920* stream)
{
    FUN_141b96400(self, stream);
    Payload_141cfc920 payload;
    ReadBytes_141cfc920(stream, &payload.first, 2);
    ReadBytes_141cfc920(stream, &payload.second, 2);
    ReadBytes_141cfc920(stream, &payload.third, 2);
    ReadBytes_141cfc920(stream, &payload.value, 4);
    self->unk18 = payload.value;
    self->unk1c = payload.first;
    self->unk1e = payload.second;
    self->unk20 = payload.third;
}
}   // namespace f4m_141cfc920

// @f4 0x141cfca10
namespace f4m_141cfca10 {
void FUN_141b96440();

void FUN_141cfca10(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141cfca10

// @f4 0x141cfca20
namespace f4m_141cfca20 {
void FUN_141b96450();

void FUN_141cfca20(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141cfca20

// @f4 0x141cfca30
namespace f4m_141cfca30 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Member member;

    void FUN_141cfca30(Arg* arg);
};

void FUN_141b964a0(Owner* owner, Arg* arg);
void FUN_141cfc810(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::FUN_141cfca30(Arg* arg)
{
    FUN_141b964a0(this, arg);
    FUN_141cfc810(&member, arg);
}
}   // namespace f4m_141cfca30

// @f4 0x141cfca70
namespace f4m_141cfca70 {
void FUN_141b964e0();

void FUN_141cfca70(void)
{
    FUN_141b964e0();
    return;
}
}   // namespace f4m_141cfca70

// @f4 0x141cfca80
namespace f4m_141cfca80 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern uint8_t DAT_142b57d10;
extern uint8_t DAT_14609bec8;

void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

struct Marker_141cfca80
{
    const void* const* vtable;  
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint16_t unk20;             
};

void FUN_141b965e0(Marker_141cfca80* marker);
extern const void* const DAT_142e34088[];
void FUN_141b966c0(Marker_141cfca80* marker, const void* arg);

struct Object_141cfca80
{
    const char* value;  
};

extern Object_141cfca80 DAT_1458d4170;
void FUN_141b41d40(Object_141cfca80* str, const char* value);
void FUN_142936bcc(const void* obj);

Marker_141cfca80* FUN_141cfca80()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    Marker_141cfca80* marker = (Marker_141cfca80*)FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, 0);
    if (marker)
    {
        FUN_141b965e0(marker);
        marker->vtable = DAT_142e34088;
        marker->unk20 = 0;
        marker->unk18 = 0x3f800000;
        FUN_141b966c0(marker, &DAT_14609bec8);
    }
    else
    {
        marker = 0;
    }

    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }

    FUN_141b966c0(marker, &DAT_1458d4170);
    return marker;
}
}   // namespace f4m_141cfca80

// @f4 0x141cfcb50
namespace f4m_141cfcb50 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned short u20;
};

extern char DAT_14609bec8[];
extern void* DAT_142e34088[];
void FUN_141b965e0();
void FUN_141b966c0(Object*, void*);

Object* FUN_141cfcb50(Object* apThis)
{
	FUN_141b965e0();
	apThis->pVtable = DAT_142e34088;
	apThis->u18 = 0x3f800000;
	apThis->u20 = 0;
	FUN_141b966c0(apThis, DAT_14609bec8);
	return apThis;
}
}   // namespace f4m_141cfcb50

// @f4 0x141cfcbe0
namespace f4m_141cfcbe0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cfca80();

void FUN_141cfcbe0(void)
{
    FUN_141cfca80();
    return;
}
}   // namespace f4m_141cfcbe0

// @f4 0x141cfcc60
namespace f4m_141cfcc60 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b96670(void* object);

// src: RTTI (BSInvMarker, vtable slot 0 is its scalar deleting destructor)
class BSInvMarker
{
public:
	virtual ~BSInvMarker() { FUN_141b96670(this); }

	void* FUN_141cfcc60(unsigned int flags);
};

void* BSInvMarker::FUN_141cfcc60(unsigned int flags)
{
	this->BSInvMarker::~BSInvMarker();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141cfcc60

// @f4 0x141cfccc0
namespace f4m_141cfccc0 {
class NiRTTI;
class BSInvMarker;
extern const NiRTTI DAT_14609beb8;

// src: RTTI identifies the receiver of FUN_141cfccc0. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSInvMarker_GetRTTI(const BSInvMarker*)
{
    return &DAT_14609beb8;
}
}   // namespace f4m_141cfccc0

// @f4 0x141cfccd0
namespace f4m_141cfccd0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned short u4;
	unsigned short u6;
	unsigned short u8;
};

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned short u1c;
	unsigned short u1e;
	unsigned short u20;
};



void FUN_141cfccd0(Object* apThis, Arg1* apArg1)
{
	apThis->u1c = (unsigned short)apArg1->u4;
	apThis->u1e = (unsigned short)apArg1->u6;
	apThis->u20 = (unsigned short)apArg1->u8;
	unsigned int v0 = apArg1->u0;
	apThis->u18 = v0;
}
}   // namespace f4m_141cfccd0

// @f4 0x141cfccf0
namespace f4m_141cfccf0 {
extern char DAT_14609bec8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141cfccf0() const;
};

const void* BGSProcedureRangeExecState::FUN_141cfccf0() const
{
    return &DAT_14609bec8;
}
}   // namespace f4m_141cfccf0

// @f4 0x141cfcd00
namespace f4m_141cfcd00 {
class BSWArray;

BSWArray* FUN_141cfcd00(BSWArray* self)
{
    return self;
}
}   // namespace f4m_141cfcd00

// @f4 0x141cfcd10
namespace f4m_141cfcd10 {
void FUN_141bc44a0();

void FUN_141cfcd10(void)
{
    FUN_141bc44a0();
    return;
}
}   // namespace f4m_141cfcd10

// @f4 0x141cfcd20
namespace f4m_141cfcd20 {
void FUN_141bc4530();

void FUN_141cfcd20(void)
{
    FUN_141bc4530();
    return;
}
}   // namespace f4m_141cfcd20

// @f4 0x141cfcd30
namespace f4m_141cfcd30 {
void FUN_141bc45d0();

void FUN_141cfcd30(void)
{
    FUN_141bc45d0();
    return;
}
}   // namespace f4m_141cfcd30

// @f4 0x141cfcd40
namespace f4m_141cfcd40 {
unsigned char FUN_141bc45e0();

bool FUN_141cfcd40()
{
    unsigned char result = FUN_141bc45e0();
    return result == 0;
}
}   // namespace f4m_141cfcd40

// @f4 0x141cfcd60
namespace f4m_141cfcd60 {
void FUN_141bc45f0();

void FUN_141cfcd60(void)
{
    FUN_141bc45f0();
    return;
}
}   // namespace f4m_141cfcd60

// @f4 0x141cfcd70
namespace f4m_141cfcd70 {
void FUN_141bc4670();

void FUN_141cfcd70(void)
{
    FUN_141bc4670();
    return;
}
}   // namespace f4m_141cfcd70

// @f4 0x141cfcd80
namespace f4m_141cfcd80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142e341f8[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_14609bee0[];
Object* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b965e0(Object*);
void* FUN_141b966c0(Object*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

Object* FUN_141cfcd80()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object* result2 = (Object*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x28, 0, 0));
    Object* value6;
    if (result2 != 0)
    {
        FUN_141b965e0(result2);
        result2->m0 = DAT_142e341f8;
        result2->m20 = 0;
        result2->m18 = 0;
        FUN_141b966c0(result2, DAT_14609bee0);
        value6 = result2;
    }
    else
    {
        value6 = 0;
    }
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b966c0(value6, DAT_1458d4170);
    return value6;
}
}   // namespace f4m_141cfcd80

// @f4 0x141cfce50
namespace f4m_141cfce50 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
};

extern char DAT_14609bee0[];
extern void* DAT_142e341f8[];
void FUN_141b965e0();
void FUN_141b966c0(Object*, void*);

Object* FUN_141cfce50(Object* apThis)
{
	FUN_141b965e0();
	apThis->u20 = 0;
	apThis->u18 = 0;
	apThis->pVtable = DAT_142e341f8;
	FUN_141b966c0(apThis, DAT_14609bee0);
	return apThis;
}
}   // namespace f4m_141cfce50

// @f4 0x141cfce90
namespace f4m_141cfce90 {
struct Object;

struct Object
{
	void** pVtable;
};

extern char DAT_14609bee0[];
extern void* DAT_142e341f8[];
void FUN_141bc4790();
void FUN_141b966c0(Object*, void*);

Object* FUN_141cfce90(Object* apThis)
{
	FUN_141bc4790();
	apThis->pVtable = DAT_142e341f8;
	FUN_141b966c0(apThis, DAT_14609bee0);
	return apThis;
}
}   // namespace f4m_141cfce90

// @f4 0x141cfced0
namespace f4m_141cfced0 {
extern "C" void* DAT_142e17dd8;
extern "C" void FUN_141b3d920(void* ptr);
extern "C" void FUN_141b96670(void* self);

struct NiIntegersExtraData_141bc4970 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void FUN_141cfced0(NiIntegersExtraData_141bc4970* self)
{
    self->vtable = &DAT_142e17dd8;
    FUN_141b3d920(self->unk20);
    self->unk20 = nullptr;
    FUN_141b96670(self);
}
}   // namespace f4m_141cfced0

// @f4 0x141cfcf10
namespace f4m_141cfcf10 {
// twin propagate: copied from matched 0x141cc6d00 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x141cfcf10 (BSWArray* BSWArray::Find(NiObjectNET* apObject))
struct RTTIEntry
{
    void*      data;
    RTTIEntry* next;
};

struct NiObjectNET;
struct NiFixedName;

extern RTTIEntry DAT_14609bed0;
extern NiFixedName DAT_14609bee0;

struct ListOwner
{
    virtual void*      Unknown0();
    virtual void*      Unknown1() throw();
    virtual RTTIEntry* GetList();
};

ListOwner* FUN_141b97a10(NiObjectNET* object, NiFixedName* name) throw();

inline bool HasEntry(ListOwner* owner)
{
    RTTIEntry* entry = owner->GetList();
    if (entry != nullptr)
    {
        do
        {
            if (entry == &DAT_14609bed0)
                return true;
            entry = entry->next;
        } while (entry);
    }
    return false;
}

inline ListOwner* DynamicCast(ListOwner* owner)
{
    if (!owner)
        return 0;
    return HasEntry(owner) ? owner : 0;
}

ListOwner* FUN_141cfcf10(NiObjectNET* object)
{
    ListOwner* result = 0;

    if (object)
        result = DynamicCast(FUN_141b97a10(object, &DAT_14609bee0));

    return result;
}
}   // namespace f4m_141cfcf10

// @f4 0x141cfcfb0
namespace f4m_141cfcfb0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cfcd80();

void FUN_141cfcfb0(void)
{
    FUN_141cfcd80();
    return;
}
}   // namespace f4m_141cfcfb0

// @f4 0x141cfcfc0
namespace f4m_141cfcfc0 {
extern "C" void* DAT_142e17dd8;
extern "C" void FUN_141b3d920(void* ptr);
extern "C" void FUN_141b96670(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct NiIntegersExtraData_141bc49b0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" NiIntegersExtraData_141bc49b0* FUN_141cfcfc0(NiIntegersExtraData_141bc49b0* self, uint32_t flags)
{
    self->vtable = &DAT_142e17dd8;
    FUN_141b3d920(self->unk20);
    self->unk20 = nullptr;
    FUN_141b96670(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141cfcfc0
