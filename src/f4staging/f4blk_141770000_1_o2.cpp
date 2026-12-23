// src/f4staging/f4blk_141770000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141771020
namespace f4m_141771020 {
extern void FUN_14174cfc0(uint64_t, uint64_t);
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern uint64_t FUN_14174d150(uint64_t, uint64_t);

void FUN_141771020(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("enableBodyDeactivationCommand Id="));
  value2 = FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  value2 = FUN_14174d030((uint64_t)(value2), (uint64_t)("value="));
  FUN_14174cfc0((uint64_t)(value2), (uint64_t)(*(uint8_t *)(argument1 + 0xc)));
  return;
}
}   // namespace f4m_141771020

// @f4 0x141771070
namespace f4m_141771070 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern void FUN_14174d150(uint64_t, uint64_t);

void FUN_141771070(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("rebuildBodyCollisionCaches Id="));
  FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771070

// @f4 0x1417710a0
namespace f4m_1417710a0 {
extern char DAT_142dc4c04[];

void* FUN_14174d030(void* self, const char* text);
void* FUN_14174d150(void* self, uint32_t value);
void* FUN_14174d1a0(void* self, float value);

struct BodyInfo_1417710a0
{
    void* unk00;
    uint32_t id;        
    float bodyValue;    
};

void* FUN_1417710a0(BodyInfo_1417710a0* info, void* unused, void* logger)
{
    uint32_t id = info->id;
    void* result = FUN_14174d030(logger, "reintegrateBody Id=");
    result = FUN_14174d150(result, id);
    result = FUN_14174d030(result, DAT_142dc4c04);
    return FUN_14174d1a0(result, info->bodyValue);
}
}   // namespace f4m_1417710a0

// @f4 0x1417710f0
namespace f4m_1417710f0 {
extern void FUN_14174cfc0(uint64_t, uint64_t);
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern uint64_t FUN_14174d150(uint64_t, uint64_t);

void FUN_1417710f0(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("removeBody Id="));
  value2 = FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  value2 = FUN_14174d030((uint64_t)(value2), (uint64_t)(" isLastInBatch="));
  FUN_14174cfc0((uint64_t)(value2), (uint64_t)(*(uint8_t *)(argument1 + 0xc)));
  return;
}
}   // namespace f4m_1417710f0

// @f4 0x141771140
namespace f4m_141771140 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern void FUN_14174d150(uint64_t, uint64_t);

void FUN_141771140(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("Reserved "));
  FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771140

// @f4 0x141771170
namespace f4m_141771170 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern void FUN_14174d150(uint64_t, uint64_t);

void FUN_141771170(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("Reserved "));
  FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771170

// @f4 0x1417711a0
namespace f4m_1417711a0 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern void FUN_14174d150(uint64_t, uint64_t);

void FUN_1417711a0(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("Reserved "));
  FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1417711a0

// @f4 0x1417711d0
namespace f4m_1417711d0 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern void FUN_14174d150(uint64_t, uint64_t);

void FUN_1417711d0(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("Reserved "));
  FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1417711d0

// @f4 0x141771200
namespace f4m_141771200 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern void FUN_14174d150(uint64_t, uint64_t);

void FUN_141771200(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("Reserved "));
  FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771200

// @f4 0x141771230
namespace f4m_141771230 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern void FUN_14174d150(uint64_t, uint64_t);

void FUN_141771230(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("Reserved "));
  FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771230

// @f4 0x141771260
namespace f4m_141771260 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern void FUN_14174d150(uint64_t, uint64_t);

void FUN_141771260(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("Reserved "));
  FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771260

// @f4 0x141771290
namespace f4m_141771290 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern void FUN_14174d150(uint64_t, uint64_t);

void FUN_141771290(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("Reserved "));
  FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771290

// @f4 0x1417712c0
namespace f4m_1417712c0 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern void FUN_14174d150(uint64_t, uint64_t);

void FUN_1417712c0(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("Reserved "));
  FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1417712c0

// @f4 0x1417712f0
namespace f4m_1417712f0 {
struct hkOstream;

hkOstream* FUN_14174d030(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* FUN_14174d150(hkOstream* out, int value);              // hkOstream::operator<< (a number)
hkOstream* FUN_14174d260(hkOstream* out, const __m128* vector);   // hkOstream::operator<< (an hkVector4f)

struct Command_1417712f0 {
    char unk00[8];
    int m_bodyId;       // 08
    char unk0c[4];
    __m128 m_angularVelocity;   // 10
};

// src: PC_PDB_2019 0x1417712f0 (hknpSetBodyAngularVelocityCommand::printCommand); the text is the strings in the function.
// Prints the command: its name, the body id and the vector.
void FUN_1417712f0(const Command_1417712f0* command, void* world, hkOstream* out)
{
    int id = command->m_bodyId;
    const __m128* vector = &command->m_angularVelocity;
    FUN_14174d260(FUN_14174d030(FUN_14174d150(FUN_14174d030(out, "setBodyAngularVelocity Id="), id), " angularVelocity="), vector);
}
}   // namespace f4m_1417712f0

// @f4 0x141771340
namespace f4m_141771340 {
struct hkOstream;

hkOstream* FUN_14174d030(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* FUN_14174d150(hkOstream* out, int value);              // hkOstream::operator<< (a number)
hkOstream* FUN_14174d260(hkOstream* out, const __m128* vector);   // hkOstream::operator<< (an hkVector4f)

struct Command_141771340 {
    char unk00[8];
    int m_bodyId;       // 08
    char unk0c[4];
    __m128 m_com;   // 10
};

// src: PC_PDB_2019 0x141771340 (hknpSetBodyCenterOfMassCommand::printCommand); the text is the strings in the function.
// Prints the command: its name, the body id and the vector.
void FUN_141771340(const Command_141771340* command, void* world, hkOstream* out)
{
    int id = command->m_bodyId;
    const __m128* vector = &command->m_com;
    FUN_14174d260(FUN_14174d030(FUN_14174d150(FUN_14174d030(out, "setBodyCenterOfMass Id="), id), " com="), vector);
}
}   // namespace f4m_141771340

// @f4 0x141771390
namespace f4m_141771390 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern uint64_t FUN_14174d150(uint64_t, uint64_t);

void FUN_141771390(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("setBodyCollisionFilterInfo Id="));
  value2 = FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  value2 = FUN_14174d030((uint64_t)(value2), (uint64_t)(" filterInfo="));
  FUN_14174d150((uint64_t)(value2), (uint64_t)(*(uint32_t *)(argument1 + 0xc)));
  return;
}
}   // namespace f4m_141771390

// @f4 0x1417713e0
namespace f4m_1417713e0 {
class hknpWorld;

__declspec(align(16)) class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(float val);
    hkOstream& operator<<(const hkVector4f& vec);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpSetBodyCollisionLookAheadDistanceCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    float m_distance;
    hkVector4f m_tempExpansionVelocity;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417713e0
void hknpSetBodyCollisionLookAheadDistanceCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyCollisionLookAheadDistance Id=" << id << " distance=" << m_distance << " tempExpansionVelocity=" << m_tempExpansionVelocity;
}
}   // namespace f4m_1417713e0

// @f4 0x141771460
namespace f4m_141771460 {
struct hkOstream;

hkOstream* FUN_14174d030(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* FUN_14174d150(hkOstream* out, int value);              // hkOstream::operator<< (a number)
hkOstream* FUN_14174d260(hkOstream* out, const __m128* vector);   // hkOstream::operator<< (an hkVector4f)

struct Command_141771460 {
    char unk00[8];
    int m_bodyId;       // 08
    char unk0c[4];
    __m128 m_linearVelocity;   // 10
};

// src: PC_PDB_2019 0x141771460 (hknpSetBodyLinearVelocityCommand::printCommand); the text is the strings in the function.
// Prints the command: its name, the body id and the vector.
void FUN_141771460(const Command_141771460* command, void* world, hkOstream* out)
{
    int id = command->m_bodyId;
    const __m128* vector = &command->m_linearVelocity;
    FUN_14174d260(FUN_14174d030(FUN_14174d150(FUN_14174d030(out, "setBodyLinearVelocity Id="), id), " linearVelocity="), vector);
}
}   // namespace f4m_141771460

// @f4 0x1417714b0
namespace f4m_1417714b0 {
class hknpWorld;

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(float val);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpSetBodyMassCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    float m_massOrNegativeDensity;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417714b0
void hknpSetBodyMassCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyMass Id=" << id << " massOrNegativeDensity=" << m_massOrNegativeDensity;
}
}   // namespace f4m_1417714b0

// @f4 0x141771500
namespace f4m_141771500 {
class hknpWorld;

class hkOstream
{
public:
    uint8_t data[24];
};

hkOstream& FUN_14174d000(hkOstream& out, uint8_t value);
hkOstream& FUN_14174d030(hkOstream& out, const char* text);
hkOstream& FUN_14174d0b0(hkOstream& out, uint16_t value);
hkOstream& FUN_14174d150(hkOstream& out, uint32_t value);

class hknpSetBodyMaterialCommand
{
public:
    uint8_t data[8];
    uint32_t m_material;
    uint16_t field0c;
    uint8_t m_collisionCacheBehavior;

    // src: PC_PDB_2019 0x141771500
    void printCommand(hknpWorld* world, hkOstream& out) const;
};

void hknpSetBodyMaterialCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    uint16_t materialId = field0c;
    uint32_t id = m_material;
    uint8_t cacheBehavior = m_collisionCacheBehavior;

    hkOstream& stream = FUN_14174d030(out, "setBodyMaterial Id=");
    hkOstream& stream2 = FUN_14174d150(stream, id);
    hkOstream& stream3 = FUN_14174d030(stream2, " materialId=");
    hkOstream& stream4 = FUN_14174d0b0(stream3, materialId);
    hkOstream& stream5 = FUN_14174d030(stream4, " cacheBehavior=");
    FUN_14174d000(stream5, cacheBehavior);
}
}   // namespace f4m_141771500

// @f4 0x141771580
namespace f4m_141771580 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern uint64_t FUN_14174d150(uint64_t, uint64_t);

void FUN_141771580(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint32_t value2;
  uint64_t value3;

  value1 = *(uint32_t *)(argument1 + 0xc);
  value2 = *(uint32_t *)(argument1 + 8);
  value3 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("setBodyMotion Id="));
  value3 = FUN_14174d150((uint64_t)(value3), (uint64_t)(value2));
  value3 = FUN_14174d030((uint64_t)(value3), (uint64_t)(" motionId="));
  FUN_14174d150((uint64_t)(value3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771580

// @f4 0x1417715d0
namespace f4m_1417715d0 {
struct Record_1417715d0
{
    uint64_t unk00;
    uint32_t bodyId;     
    uint16_t propertiesId; 
};

void* FUN_14174d030(void* stream, const char* text);
void* FUN_14174d150(void* stream, uint32_t value);
void FUN_14174d0b0(void* stream, uint16_t value);

void FUN_1417715d0(Record_1417715d0* record, void* unused, void* stream)
{
    uint16_t propertiesId = record->propertiesId;
    uint32_t bodyId = record->bodyId;

    void* result = FUN_14174d030(stream, "setBodyMotionProperties Id=");
    result = FUN_14174d150(result, bodyId);
    result = FUN_14174d030(result, " propertiesId=");
    FUN_14174d0b0(result, propertiesId);
}
}   // namespace f4m_1417715d0

// @f4 0x141771620
namespace f4m_141771620 {
class hknpWorld;

__declspec(align(16)) class hkQuaternionf
{
public:
    float m_vec[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(int val);
    hkOstream& operator<<(const hkQuaternionf& q);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpSetBodyOrientationCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    int m_pivot;
    int m_activationBehavior;
    hkQuaternionf m_orientation;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x141771620
void hknpSetBodyOrientationCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyOrientation Id=" << id << " orientation=" << m_orientation << " pivot=" << m_pivot << " activationBehavior=" << m_activationBehavior;
}
}   // namespace f4m_141771620

// @f4 0x1417716b0
namespace f4m_1417716b0 {
class hknpWorld;

__declspec(align(16)) class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(int val);
    hkOstream& operator<<(const hkVector4f& vec);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpSetBodyPositionCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    int m_activationBehavior;
    hkVector4f m_position;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417716b0
void hknpSetBodyPositionCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyPosition Id=" << id << " position=" << m_position << " activationBehavior=" << m_activationBehavior;
}
}   // namespace f4m_1417716b0

// @f4 0x141771730
namespace f4m_141771730 {
struct hknpWorld;

struct hkOstream
{
    hkOstream& operator<<(const char* text);
    hkOstream& operator<<(unsigned int value);
    hkOstream& operator<<(char value);
};

struct hknpSetBodyQualityCommand
{
    uint8_t pad0[8];
    uint32_t m_qualityId;
    unsigned char m_qualityIdByte;
    unsigned char m_collisionCacheBehavior;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

extern char DAT_142dc4d70[];
extern char DAT_142dc4d88[];
extern char DAT_142dc4d60[];

hkOstream& FUN_14174d000(hkOstream& stream, char value);
hkOstream& FUN_14174d030(hkOstream& stream, const char* text);
hkOstream& FUN_14174d150(hkOstream& stream, unsigned int value);

// src: PC_PDB_2019 0x141771730
void hknpSetBodyQualityCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    unsigned char qualityId = m_qualityIdByte;
    unsigned int id = m_qualityId;
    const hknpSetBodyQualityCommand* self = this;
    hkOstream& stream = FUN_14174d030(out, DAT_142dc4d70);
    hkOstream& stream2 = FUN_14174d150(stream, id);
    hkOstream& stream3 = FUN_14174d030(stream2, DAT_142dc4d88);
    hkOstream& stream4 = FUN_14174d000(stream3, (char)qualityId);
    unsigned char cacheBehavior = self->m_collisionCacheBehavior;
    hkOstream& stream5 = FUN_14174d030(stream4, DAT_142dc4d60);
    FUN_14174d000(stream5, (char)cacheBehavior);
}
}   // namespace f4m_141771730

// @f4 0x1417717b0
namespace f4m_1417717b0 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern void FUN_14174d100(uint64_t, uint64_t);
extern uint64_t FUN_14174d150(uint64_t, uint64_t);

void FUN_1417717b0(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("setBodyShape Id="));
  value2 = FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  value2 = FUN_14174d030((uint64_t)(value2), (uint64_t)(" shape="));
  FUN_14174d100((uint64_t)(value2), (uint64_t)(*(uint32_t *)(argument1 + 0x10)));
  return;
}
}   // namespace f4m_1417717b0

// @f4 0x141771800
namespace f4m_141771800 {
// src: PC_PDB_2019 0x141771800 (hknpSetBodyTransformCommand::printCommand, hknpCommands.cpp)

class hknpWorld;

class hkTransformf
{
public:
	float m_rotation[3][4];
	float m_translation[4];
};

class hkOstream
{
public:
	hkOstream& operator<<(const char* str);
	hkOstream& operator<<(unsigned int value);
	hkOstream& operator<<(int value);
	hkOstream& operator<<(const hkTransformf& transform);
};

struct hknpActivationBehavior
{
	enum Enum { ACTIVATE, DO_NOT_ACTIVATE };
};

struct hknpBodyId
{
	unsigned int m_serialAndIndex;
	unsigned int value() const { return m_serialAndIndex; }
};

struct hkCommand
{
	unsigned short m_secondaryType;
	unsigned short m_sizePaddedTo16;
	unsigned char m_filterBits;
	unsigned char m_primaryType;
};

struct hknpApiCommand : public hkCommand
{
};

struct hknpSetBodyTransformCommand : public hknpApiCommand
{
	hknpBodyId m_bodyId;
	hknpActivationBehavior::Enum m_activationBehavior;
	hkTransformf m_transform;

	void printCommand(hknpWorld* world, hkOstream& out) const;
};

void hknpSetBodyTransformCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
	out << "setBodyTransform Id=" << m_bodyId.value()
		<< " transform=" << m_transform
		<< " activationBehavior=" << m_activationBehavior;
}
}   // namespace f4m_141771800

// @f4 0x141771880
namespace f4m_141771880 {
class hknpWorld;

__declspec(align(16)) class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(const hkVector4f& vec);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpSetBodyVelocityCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    hkVector4f m_linVelocity;
    hkVector4f m_angVelocity;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x141771880
void hknpSetBodyVelocityCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    const hkVector4f& ang = m_angVelocity;
    const hkVector4f& lin = m_linVelocity;
    out << "setBodyVelocity Id=" << id << " linearVelocity=" << lin << " angularVelocity=" << ang;
}
}   // namespace f4m_141771880

// @f4 0x141771900
namespace f4m_141771900 {
struct hknpWorld;

struct hkOstream_771900
{
    uint8_t pad00[0x18];
};

struct hknpSetMaterialFrictionCommand
{
    uint8_t pad00[0xc];
    uint16_t m_materialId;
    int16_t m_dynamicFriction;

    void printCommand(hknpWorld* world, hkOstream_771900& out) const;
};

extern const char DAT_142dc4ea0[];
extern const char DAT_142dc4eb8[];

extern "C" {
    hkOstream_771900& FUN_14174d030(hkOstream_771900& out, const char* text);
    hkOstream_771900& FUN_14174d0b0(hkOstream_771900& out, uint16_t value);
    hkOstream_771900& FUN_14174d1a0(hkOstream_771900& out, float value);
}

// src: PC_PDB_2019 0x141771900
void hknpSetMaterialFrictionCommand::printCommand(hknpWorld* world, hkOstream_771900& out) const
{
    union {
        uint32_t bits;
        float value;
    } friction;

    friction.bits = static_cast<uint32_t>(static_cast<int>(m_dynamicFriction) << 16);
    uint16_t materialId = m_materialId;

    hkOstream_771900* stream = &FUN_14174d030(out, DAT_142dc4ea0);
    stream = &FUN_14174d0b0(*stream, materialId);
    stream = &FUN_14174d030(*stream, DAT_142dc4eb8);
    FUN_14174d1a0(*stream, friction.value);
}
}   // namespace f4m_141771900

// @f4 0x141771960
namespace f4m_141771960 {
class hknpWorld;

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned short val);
    hkOstream& operator<<(float val);
};

struct hkHalf
{
    float getFloat() const
    {
        union
        {
            int32_t i;
            float f;
        } u;
        u.i = static_cast<int32_t>(m_value) << 16;
        return u.f;
    }

    int16_t m_value;
};

struct hknpMaterialId
{
    uint16_t m_value;
};

struct hknpApiCommand
{
    uint32_t m_pad[3];
};

struct hknpSetMaterialRestitutionCommand : public hknpApiCommand
{
    hknpMaterialId m_materialId;
    hkHalf m_restitution;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x141771960
void hknpSetMaterialRestitutionCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint16_t id = m_materialId.m_value;
    out << "setMaterialRestitution Id=" << id << " restitution=" << m_restitution.getFloat();
}
}   // namespace f4m_141771960

// @f4 0x1417719c0
namespace f4m_1417719c0 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkOstream {
public:
    uint8_t pad[24];
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(const hkVector4f& vec);
};

class hknpWorld;

struct hknpApiCommand {
    uint64_t unk0;
    unsigned int m_bodyId;
};

struct hknpSetPointVelocityCommand : public hknpApiCommand {
    hkVector4f m_velocity;
    hkVector4f m_position;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417719c0
void hknpSetPointVelocityCommand::printCommand(hknpWorld* world, hkOstream& out) const {
    unsigned int id = m_bodyId;
    const hkVector4f& velocity = m_velocity;
    const hkVector4f& position = m_position;
    out << "setPointVelocity Id=" << id << " velocity=" << velocity << " position=" << position;
}
}   // namespace f4m_1417719c0

// @f4 0x141771a40
namespace f4m_141771a40 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hknpWorld;

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(const hkVector4f& v);
};

struct hkCommand
{
    uint16_t m_sizePaddedTo16;
    uint8_t  m_filterBits;
    uint8_t  m_primaryType;
    uint16_t m_secondaryType;
};

struct hknpApiCommand : public hkCommand
{
};

struct hknpSetWorldGravityCommand : public hknpApiCommand
{
    void printCommand(hknpWorld* world, hkOstream& out) const;

    hkVector4f m_gravity;
};

// src: PC_PDB_2019 0x141771a40
void hknpSetWorldGravityCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "setGravity " << m_gravity;
}
}   // namespace f4m_141771a40

// @f4 0x141771a70
namespace f4m_141771a70 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern void FUN_14174d150(uint64_t, uint64_t);

void FUN_141771a70(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("updateBodyCollisionCaches Id="));
  FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771a70

// @f4 0x141771aa0
namespace f4m_141771aa0 {
class hknpWorld;

class hkOstream
{
public:
    hkOstream& operator<<(const char* s);
    hkOstream& operator<<(unsigned int i);
};

struct hknpApiCommand
{
    uint8_t m_header[8];
    uint32_t m_bodyId;
};

struct hknpUpdateBodyFlagsCommand : hknpApiCommand
{
    void printCommand(hknpWorld* world, hkOstream& out) const;
    bool m_enable;
    uint32_t m_flags;
};

// src: PC_PDB_2019 0x141771aa0
void hknpUpdateBodyFlagsCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    unsigned int id = m_bodyId;
    const char* state = m_enable ? "enable" : "disable";
    out << "updateBodyFlagsCommand Id=" << id << state << " flags=" << m_flags;
}
}   // namespace f4m_141771aa0

// @f4 0x141771ba0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141771ba0 {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
struct hknpDeactivationState
{
    void initDeactivationState(int random, bool enableDeactivation);
    unsigned int m_referencePosition;
    unsigned int m_referenceOrientation;
    short m_accumVelocityDiff;
    unsigned char m_frameCounter;
    unsigned char m_numDeactivationChecks;
    unsigned char m_velocityScaleSquared[2];
};
// src: PDB 1.10.155
void hknpDeactivationState::initDeactivationState(int random, bool enableDeactivation)
{
    m_frameCounter = (unsigned char)(random & 3);
    m_numDeactivationChecks = enableDeactivation ? 0 : 0xff;
    hkSimdFloat32 scale;
    scale.setFromFloat(1024.0f);
    hkVector4f pos;
    pos.setAll(scale);
    pos.mul(hkVector4f::getConstant<HK_QUADREAL_1>());
    pos.mul(hkVector4f::getZero());
    hkIntVector iv; iv.setConvertF32toS32(pos);
    hkIntVector m; m.setAll(0x3ff);
    hkIntVector a; a.setAnd(iv, m);
    hkIntVector s1; s1.setShiftLeft32<10>(a);
    hkIntVector s2; s2.setShiftLeft32<20>(a);
    hkIntVector r; r.setPermutation<hkVectorPermutation::YZWX>(s1);
    hkIntVector t; t.setPermutation<hkVectorPermutation::ZWXY>(s2);
    r.setOr(r, a); r.setOr(r, t);
    r.store<1>(&m_referencePosition);
    hkVector4f q(1.1f,1.1f,1.1f,1.1f);
    hkVector4f k; k.setAll(128.0f);
    hkVector4f inv; inv.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(k, q);
    inv.mul(hkVector4f::getConstant<HK_QUADREAL_0001>());
    hkIntVector i2; i2.setConvertF32toS32(inv);
    hkIntVector c; c.setAll(0x7f);
    i2.setAddU32(i2, c);
    i2.setConvertSaturateS32ToS16(i2, i2);
    i2.setConvertSaturateS16ToU8(i2, i2);
    i2.store<1>(&m_referenceOrientation);
}
}   // namespace f4m_141771ba0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
