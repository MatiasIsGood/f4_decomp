// src/f4staging/f4blk_1404a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1404a6020
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404a6020 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSCameraShot;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSCameraShot, 99>* FUN_1404a6020(ConcreteFormFactory<BGSCameraShot, 99>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSCameraShot, 99>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404a6020
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a6090
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404a6090 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSCameraShot;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSCameraShot, 99>* FUN_1404a6090(ConcreteFormFactory<BGSCameraShot, 99>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSCameraShot, 99>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404a6090
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a6100
namespace f4m_1404a6100 {
class BGSCameraShot;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1404a2d50(BGSCameraShot* shot);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

BGSCameraShot* FUN_1404a6100(BGSCameraShot* shot, unsigned int flags)
{
    FUN_1404a2d50(shot);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, shot, false);
    }
    return shot;
}
}   // namespace f4m_1404a6100

// @f4 0x1404a6160
namespace f4m_1404a6160 {
class MemoryManager;
class BGSCameraShot;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSCameraShot* FUN_1404a2c90(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSCameraShot, static_cast<ENUM_FORM_ID>(99)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSCameraShot* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSCameraShot* ConcreteFormFactory<BGSCameraShot, static_cast<ENUM_FORM_ID>(99)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xa8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1404a2c90(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404a6160

// @f4 0x1404a6200
namespace f4m_1404a6200 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSCameraShot factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSCameraShotFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x63);
}
}   // namespace f4m_1404a6200

// @f4 0x1404a6210
namespace f4m_1404a6210 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404a6210(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404a6210

// @f4 0x1404a6220
namespace f4m_1404a6220 {
struct Object_1404a6220
{
    uint32_t FUN_1404a6220() const;

    uint8_t unk00[0x6C];
    uint32_t unkBits : 6; // 0x6C
    uint32_t flag : 1;    // bit 6
};

// Returns flag bit 6.
uint32_t Object_1404a6220::FUN_1404a6220() const
{
    return flag;
}
}   // namespace f4m_1404a6220

// @f4 0x1404a6230
namespace f4m_1404a6230 {
struct Object_1404a6230
{
    uint32_t FUN_1404a6230() const;

    uint8_t unk00[0x6C];
    uint32_t unkBits : 7; // 0x6C
    uint32_t flag : 1;    // bit 7
};

// Returns flag bit 7.
uint32_t Object_1404a6230::FUN_1404a6230() const
{
    return flag;
}
}   // namespace f4m_1404a6230

// @f4 0x1404a6240
namespace f4m_1404a6240 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSCameraShot factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSCameraShotFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1404a6240

// @f4 0x1404a6250
namespace f4m_1404a6250 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404a6250(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404a6250

// @f4 0x1404a6260
namespace f4m_1404a6260 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSCameraShot factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_1404a6260(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(43);
}
}   // namespace f4m_1404a6260

// @f4 0x1404a6270
namespace f4m_1404a6270 {
struct Record_1404a6270
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    unsigned char unk34;
    unsigned char unk35;
    unsigned char unk36;
    unsigned char unk37;
    unsigned char unk38;
    unsigned char unk39;
    unsigned char unk3a;
    unsigned char unk3b;
    unsigned char unk3c;
    unsigned char unk3d;
    unsigned char unk3e;
    unsigned char unk3f;
    unsigned char unk40;
    unsigned char unk41;
    unsigned char unk42;
    unsigned char unk43;
    unsigned char unk44;
    unsigned char unk45;
    unsigned char unk46;
    unsigned char unk47;
    unsigned char unk48;
    unsigned char unk49;
    unsigned char unk4a;
    unsigned char unk4b;
    unsigned char unk4c;
    unsigned char unk4d;
    unsigned char unk4e;
    unsigned char unk4f;
    unsigned char unk50;
    unsigned char unk51;
    unsigned char unk52;
    unsigned char unk53;
    unsigned char unk54;
    unsigned char unk55;
    unsigned char unk56;
    unsigned char unk57;
    unsigned char unk58;
    unsigned char unk59;
    unsigned char unk5a;
    unsigned char unk5b;
    unsigned char unk5c;
    unsigned char unk5d;
    unsigned char unk5e;
    unsigned char unk5f;
    unsigned char unk60;
    unsigned char unk61;
    unsigned char unk62;
    unsigned char unk63;
    unsigned char unk64;
    unsigned char unk65;
    unsigned char unk66;
    unsigned char unk67;
    unsigned char unk68;
    unsigned char unk69;
    unsigned char unk6a;
    unsigned char unk6b;
    bool flag : 1;
};
bool FUN_1404a6270(const Record_1404a6270* record)
{
    return record->flag;
}
}   // namespace f4m_1404a6270

// @f4 0x1404a6280
namespace f4m_1404a6280 {
// src: reasoned name
struct Entry {
    char unknown000[0x10];
    uint16_t id;
    char unknown012[6];
    uint32_t count;
    char unknown01c[8];
    uint8_t kind;
    char unknown025[3];
    void* data;

    void* FUN_1404a6280(uint32_t* outId, uint32_t* outCount, uint8_t* outKind) const;
};

// Reports the id, count and kind, and returns the data.
void* Entry::FUN_1404a6280(uint32_t* outId, uint32_t* outCount, uint8_t* outKind) const
{
    *outId = id;
    *outCount = count;
    *outKind = kind;
    return data;
}
}   // namespace f4m_1404a6280

// @f4 0x1404a62a0
namespace f4m_1404a62a0 {
uint64_t FUN_1404a62a0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (!(value1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x10);
        *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(value2);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value1 + 0x18);
        *reinterpret_cast<uint32_t*>(arg3) = value4;
        const uint8_t value6 = *reinterpret_cast<const uint8_t*>(value1 + 0x24);
        *reinterpret_cast<uint8_t*>(arg4) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value1 + 0x28);
        return value8;
    }
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint32_t*>(arg3) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint8_t*>(arg4) = static_cast<uint8_t>(value1);
    return value1;
}
}   // namespace f4m_1404a62a0

// @f4 0x1404a62d0
namespace f4m_1404a62d0 {
class Unk4A62D0 {
public:
    unsigned char FUN_1404a62d0();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4C;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5C;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6C;
};

unsigned char Unk4A62D0::FUN_1404a62d0()
{
    return (unk6C & 2) != 0;
}
}   // namespace f4m_1404a62d0

// @f4 0x1404a62e0
namespace f4m_1404a62e0 {
struct Record_1404a62e0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned int unk68;
    unsigned int flags;
};
unsigned char FUN_1404a62e0(const Record_1404a62e0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404a62e0

// @f4 0x1404a62f0
namespace f4m_1404a62f0 {
float FUN_1404a62f0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x84);
}
}   // namespace f4m_1404a62f0

// @f4 0x1404a6300
namespace f4m_1404a6300 {
struct Vector_1404a6300
{
    float x, y, z;
};

// src: reasoned - initializes a three-component vector to the positive Z axis.
void InitializeUnitZ(Vector_1404a6300* value)
{
    value->x = 0.0f;
    value->y = 0.0f;
    value->z = 1.0f;
}
}   // namespace f4m_1404a6300

// @f4 0x1404a6310
namespace f4m_1404a6310 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Vector3_1404a6310 
{
    float v[3];
};

struct Vector3Pair_1404a6310
{
    Vector3_1404a6310 first;
    Vector3_1404a6310 second;
    float scale;
};

void FUN_1404a6310(Vector3Pair_1404a6310* pair)
{
    const float* source[3] = { &DAT_145c08da0, &DAT_145c08da4, &DAT_145c08da8 };
    for (int i = 0; i < 3; ++i)
    {
        pair->first.v[i] = *source[i];
    }
    for (int i = 0; i < 3; ++i)
    {
        pair->second.v[i] = *source[i];
    }
    pair->scale = 1.0f;
}
}   // namespace f4m_1404a6310

// @f4 0x1404a6370
namespace f4m_1404a6370 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};

extern const NiPoint3 DAT_145c08da0, DAT_1438487e0;
extern unsigned DAT_1438cce04;

struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
  long release() {
    long left = _InterlockedDecrement(&refCount);
    if (!left)
      DeleteThis();
    return left;
  }
};

struct CameraNodeRef {
  NiRefObject *ptr;
  void reset() {
    NiRefObject *old = ptr;
    if (old) {
      ptr = 0;
      old->release();
    }
  }
};

struct CameraTask;
extern void FUN_140195840(CameraTask **, CameraTask *);

struct ShotMotion {
  NiPoint3 position, velocity;
  float scale;
  void reset() {
    position = DAT_145c08da0;
    velocity = DAT_145c08da0;
    scale = 1.0f;
  }
};

struct CameraShotState {
  char cameraSettings[0x38];
  float time, timeRate, timeScale;
  char shotSettings[0x1c];
  ShotMotion motion, focusMotion;
  char interpolation[0x28];
  NiPoint3 direction;
  CameraNodeRef source;
  void *sourceContext;
  CameraNodeRef target;
  void *targetContext;
  unsigned sourceHandle, targetHandle;
  CameraNodeRef sourceNode, targetNode;
  CameraTask *task;
  void *taskContext;
  void *currentShot;
  void *shotContext;
  unsigned char index, shotMode, playing, blend, enabled;
  NiPoint3 offset;
};

void FUN_1404a6370(CameraShotState *state) {
  state->time = 0;
  state->timeRate = 0;
  state->timeScale = 1;
  state->motion.reset();
  state->direction = DAT_1438487e0;
  state->focusMotion.reset();
  state->focusMotion.position = DAT_1438487e0;
  state->source.reset();
  state->target.reset();
  state->sourceHandle = DAT_1438cce04;
  state->targetHandle = DAT_1438cce04;
  state->sourceNode.reset();
  state->targetNode.reset();
  FUN_140195840(&state->task, 0);
  state->index = 0xff;
  state->offset = DAT_145c08da0;
  state->currentShot = 0;
  state->playing = false;
  state->enabled = true;
}
}   // namespace f4m_1404a6370

// @f4 0x1404a65b0
namespace f4m_1404a65b0 {
struct Vector3
{
    float x;
    float y;
    float z;

    void Set(const Vector3& value)
    {
        x = value.x;
        y = value.y;
        z = value.z;
    }
};

extern Vector3 DAT_145c08da0;

struct Pose
{
    Vector3 position;
    Vector3 rotation;
    float scale;

    void Reset()
    {
        position.Set(DAT_145c08da0);
        rotation.Set(DAT_145c08da0);
        scale = 1.0f;
    }
};

struct FixedString
{
    const void* entry;
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
FixedString* FUN_141b41d40(FixedString* destination, const char* value);
FixedString* FUN_141b41ed0(FixedString* destination, const FixedString* source);
void FUN_142b57d10();
int FUN_142936bcc(void (*cleanup)());

struct PoseState
{
    Pose initialPose;
    Pose currentPose;
    Vector3 referenceOffset;
    Pose targetPose;
    Pose previousPose;
    Pose referencePose;
    Pose blendedPose;
    Vector3 linearVelocity;
    Vector3 angularVelocity;
    Vector3 localOffset;
    void* activeTarget;
    void* previousTarget;
    void* pendingTarget;
    Pose fallbackPose;
    FixedString label;
    Vector3 labelOffset;
    uint32_t flags;
    bool active;
    bool dirty;
};

void FUN_1404a65b0(PoseState* state)
{
    state->initialPose.Reset();
    state->currentPose.Reset();
    state->targetPose.Reset();
    state->blendedPose.Reset();

    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41ed0(&state->label, &DAT_1458d4170);
    state->dirty = true;
    state->activeTarget = 0;
    state->pendingTarget = 0;
}
}   // namespace f4m_1404a65b0

// @f4 0x1404a67f0
namespace f4m_1404a67f0 {
struct NiPoint4 // src: PDB 1.10.155
{
    float x, y, z, w;
};

struct NiMatrix3 // src: PDB 1.10.155
{
    NiPoint4 m_pEntry[3];
};

struct NiTransform // src: PDB 1.10.155
{
    NiMatrix3 m_Rotate;
};

static inline void setComponents(NiPoint4& dst, float x, float y, float z, float w)
{
    dst.x = x;
    dst.y = y;
    dst.z = z;
    dst.w = w;
}

static inline void setYzw(NiPoint4& dst, float y, float z, float w)
{
    dst.y = y;
    dst.z = z;
    dst.w = w;
}

class NiAVObject // src: PDB 1.10.155
{
public:
    void SetWorldRotate(const NiMatrix3& kRot); // src: PC_PDB_2019 0x1404a67f0

private:
    char pad0[0x70];
    NiTransform m_kWorld;
};

void NiAVObject::SetWorldRotate(const NiMatrix3& kRot)
{
    setComponents(m_kWorld.m_Rotate.m_pEntry[0], kRot.m_pEntry[0].x, kRot.m_pEntry[0].y, kRot.m_pEntry[0].z, kRot.m_pEntry[0].w);
    {
        float x = kRot.m_pEntry[1].x;
        float y = kRot.m_pEntry[1].y;
        float z = kRot.m_pEntry[1].z;
        float w = kRot.m_pEntry[1].w;
        m_kWorld.m_Rotate.m_pEntry[1].x = x;
        setYzw(m_kWorld.m_Rotate.m_pEntry[1], y, z, w);
    }
    {
        float x = kRot.m_pEntry[2].x;
        float y = kRot.m_pEntry[2].y;
        float z = kRot.m_pEntry[2].z;
        float w = kRot.m_pEntry[2].w;
        m_kWorld.m_Rotate.m_pEntry[2].x = x;
        setYzw(m_kWorld.m_Rotate.m_pEntry[2], y, z, w);
    }
}
}   // namespace f4m_1404a67f0

// @f4 0x1404a6880
namespace f4m_1404a6880 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToA0And4ToA4And8ToA8(uint32_t* dest, const uint32_t* src) {
    dest[40] = src[0];
    dest[41] = src[1];
    dest[42] = src[2];
}
}   // namespace f4m_1404a6880

// @f4 0x1404a6c00
namespace f4m_1404a6c00 {
extern "C" void* DAT_142c8bd18;
extern "C" void* DAT_142c8bf78;

void FUN_140151e30(void* object);
void FUN_14014fa00(void* subobject);
void FUN_141b41ca0(void* subobject);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);

struct CollisionLayer_1404a6c00
{
    void** formVtable;               
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint16_t unk18;                  
    uint8_t flags;                   
    uint8_t unk1b;                   
    uint32_t unk1c;                  
    void** descriptionVtable;        
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint32_t field38;                
    uint32_t field3c;                
    uint32_t unk40;                  
    uint32_t unk44;                  
    uint64_t unk48;                  
    BSTArrayHeapAllocator storage;   
    BSTArrayBase count;              
};

CollisionLayer_1404a6c00* FUN_1404a6c00(CollisionLayer_1404a6c00* object)
{
    FUN_140151e30(object);
    FUN_14014fa00(&object->descriptionVtable);
    object->formVtable = &DAT_142c8bd18;
    object->descriptionVtable = &DAT_142c8bf78;
    object->field38 = -1;
    object->field3c = 0;
    object->unk40 = 0;
    FUN_141b41ca0(&object->unk48);
    FUN_141b10fd0(&object->storage);
    FUN_141b10d00(&object->count);
    object->flags = 0x88;
    return object;
}
}   // namespace f4m_1404a6c00

// @f4 0x1404a6c70
namespace f4m_1404a6c70 {
extern "C" uint8_t DAT_142c8bd18[];  // src: RTTI - BGSCollisionLayer vtable
extern "C" uint8_t DAT_142c8bf78[];  // src: RTTI - BGSCollisionLayer TESDescription vtable
extern "C" uint8_t DAT_142c4bf38[];  // src: RTTI - BaseFormComponent vtable
extern "C" void FUN_141b10fc0(void* base);
extern "C" void FUN_141b11250(void* allocator);
extern "C" void FUN_141b41e60(void* string);
extern "C" void FUN_140152030(void* form);

// The collision layer's element array: allocator block, element count, and the
// teardown the description base performs.  src: reasoned name
struct LayerArray
{
    BSTArrayHeapAllocator m_kAlloc;  // 0x00
    BSTArrayBase m_kBase;            // 0x10

    ~LayerArray() throw()
    {
        if (m_kAlloc.data != 0)
        {
            m_kAlloc.Deallocate();
            m_kBase.size = 0;
        }
        FUN_141b10fc0(&m_kBase);
        FUN_141b11250(&m_kAlloc);
    }
};

// The editor-id string member.  src: reasoned name
struct LayerString
{
    void* m_pData;  // 0x00

    ~LayerString() throw()
    {
        FUN_141b41e60(this);
    }
};

// The component base; its teardown only restores the component vtable.
// src: reasoned name
struct LayerBaseComponent
{
    void* m_pDescriptionVtable;  // 0x00

    ~LayerBaseComponent() throw()
    {
        m_pDescriptionVtable = DAT_142c4bf38;
    }
};

// The description base: the editor string, the array and their teardown.
// src: reasoned name
struct LayerDescriptionBase : LayerBaseComponent
{
    uint8_t m_auGap08[0x20];      // 0x08
    LayerString m_kEditorString;  // 0x28
    LayerArray m_kArray;          // 0x30

    __forceinline ~LayerDescriptionBase() throw()
    {
        if (m_kArray.m_kAlloc.data != 0)
        {
            m_kArray.m_kAlloc.Deallocate();
            m_kArray.m_kBase.size = 0;
        }
    }
};

// The form base whose destructor completes the teardown.  src: reasoned name
struct LayerFormBase
{
    void* m_pFormVtable;      // 0x00
    uint8_t m_auGap08[0x18];  // 0x08

    ~LayerFormBase() throw()
    {
        FUN_140152030(this);
    }
};

// The collision layer form.  src: RTTI (??_7BGSCollisionLayer@@6B@)
struct BGSCollisionLayer : LayerFormBase, LayerDescriptionBase
{
    ~BGSCollisionLayer() throw();
};

// Destroys the layer: restores the vtables and runs the base-class teardown.
// src: RTTI (BGSCollisionLayer)
BGSCollisionLayer::~BGSCollisionLayer() throw()
{
    this->m_pFormVtable = DAT_142c8bd18;
    this->m_pDescriptionVtable = DAT_142c8bf78;
}
}   // namespace f4m_1404a6c70

// @f4 0x1404a6d00
namespace f4m_1404a6d00 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DESC = 0x43534544,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_GNAM = 0x4D414E47,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_INTV = 0x56544E49,
    CHUNK_CNAM = 0x4D414E43,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* FUN_141b41fe0() const;                            // the string (c_str)
    BSFixedString* FUN_141b41d40(const char* string);             // constructor
    BSFixedString& FUN_141b41fc0(BSFixedString& other);           // move assignment
    void FUN_141b41e60();                                         // destructor
    uint32_t QLength() const;

    const char* m_data;
};

class ScrapHeap
{
public:
    void* FUN_141b13f70(size_t size, uint32_t alignment);         // Allocate
    void FUN_141b14580(void* memory);                             // Deallocate
};

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (TESDescription)
class TESDescription
{
public:
    virtual ~TESDescription();
    static void LoadDescriptionData(TESDescription* description, TESFile* file);

    uint8_t pad08[0x18 - 0x08];
};

class BGSCollisionLayer;

// src: symbol map (BSTArray<BGSCollisionLayer*, BSTArrayHeapAllocator>)
class CollisionLayerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool FUN_1404a86a0(uint32_t count);                           // SetSize

    BGSCollisionLayer** data_() const { return static_cast<BGSCollisionLayer**>(data); }
};

// src: RTTI (BGSCollisionLayer)
class BGSCollisionLayer : public TESForm, public TESDescription
{
public:
    virtual bool Load(TESFile* file);

    uint32_t m_collisionIndex;          // 38 BNAM
    uint32_t m_debugColor;              // 3c FNAM
    uint32_t m_flags;                   // 40 GNAM
    BSFixedString m_name;               // 48 MNAM
    CollisionLayerArray m_collidesWith; // 50 CNAM
};

// src: symbol map (BGSCollisionLayer::Load)
bool BGSCollisionLayer::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
    FUN_140154520(file);
    uint32_t count = (uint32_t)-1;
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_DESC:
            TESDescription::LoadDescriptionData(static_cast<TESDescription*>(this), file);
            break;
        case CHUNK_BNAM:
            file->FUN_1401317f0(&m_collisionIndex, sizeof(m_collisionIndex));
            break;
        case CHUNK_FNAM:
            file->FUN_1401317f0(&m_debugColor, sizeof(m_debugColor));
            break;
        case CHUNK_GNAM:
            file->FUN_1401317f0(&m_flags, sizeof(m_flags));
            break;
        case CHUNK_MNAM: {
            char buffer[0x104];
            file->FUN_1401317f0(buffer, sizeof(buffer));
            BSFixedString name;
            m_name.FUN_141b41fc0(*name.FUN_141b41d40(buffer));
            name.FUN_141b41e60();
            break;
        }
        case CHUNK_INTV:
            file->FUN_1401317f0(&count, sizeof(count));
            break;
        case CHUNK_CNAM:
            if (count) {
                uint32_t* formIDs = (uint32_t*)GetMemoryManager().GetThreadScrapHeap()->FUN_141b13f70(count * sizeof(uint32_t), 8);
                file->FUN_1401317f0(formIDs, count * 4);
                m_collidesWith.FUN_1404a86a0(count);
                for (uint32_t i = 0; i < count; ++i)
                    m_collidesWith.data_()[i] = (BGSCollisionLayer*)(uintptr_t)formIDs[i];
                GetMemoryManager().GetThreadScrapHeap()->FUN_141b14580(formIDs);
            }
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    outer.Restore();
    return true;
}
}   // namespace f4m_1404a6d00
