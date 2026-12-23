// src/f4staging/f4blk_141df0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141df3000
namespace f4m_141df3000 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df3000(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df3000

// @f4 0x141df3010
namespace f4m_141df3010 {
class hkFinishLoadedObjectFlag
{
public:
    int m_value;  // 0x00
};

class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Unk00();
};

class hkpRagdollLimitsData : public hkpConstraintData
{
public:
    hkpRagdollLimitsData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    uint8_t m_pad[0xe8];  // 0x08
};

void* FUN_141df3010()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkpRagdollLimitsData temp(flag);
    return *(void**)&temp;
}
}   // namespace f4m_141df3010

// @f4 0x141df30d0
namespace f4m_141df30d0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f77110(void* apThis);

void FUN_141df30d0(void* apThis)
{
	if (apThis)
		FUN_141f77110(apThis);
}
}   // namespace f4m_141df30d0

// @f4 0x141df30f0
namespace f4m_141df30f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df30f0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df30f0

// @f4 0x141df3100
namespace f4m_141df3100 {
// src: PC_PDB_2019 0x141df3100

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class DynamicAnimationTaggingGenerator
{
public:
    DynamicAnimationTaggingGenerator(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xa0];
};

void* getVtableDynamicAnimationTaggingGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    DynamicAnimationTaggingGenerator shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141df3100

// @f4 0x141df3150
namespace f4m_141df3150 {
// Empty stub: returns immediately without touching any state.
void FUN_141df3150() {
}
}   // namespace f4m_141df3150

// @f4 0x141df3160
namespace f4m_141df3160 {
// Empty stub: returns immediately without touching any state.
void FUN_141df3160() {
}
}   // namespace f4m_141df3160

// @f4 0x141df3170
namespace f4m_141df3170 {
extern uint8_t DAT_142e7fea8[];
extern void FUN_1419c8290(void);

void FUN_141df3170(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e7fea8);
  }
  return;
}
}   // namespace f4m_141df3170

// @f4 0x141df31a0
namespace f4m_141df31a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df31a0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df31a0

// @f4 0x141df31b0
namespace f4m_141df31b0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_value;  // 0x00
};

class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Unk00();
};

class hkpRotationalConstraintData : public hkpConstraintData
{
public:
    hkpRotationalConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    uint8_t m_pad[0x98];  // 0x08
};

void* FUN_141df31b0()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkpRotationalConstraintData temp(flag);
    return *(void**)&temp;
}
}   // namespace f4m_141df31b0

// @f4 0x141df31f0
namespace f4m_141df31f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e7fea8[];
void FUN_1419c8290(void*);

void* FUN_141df31f0(Object* apArg1)
{
    FUN_1419c8290(apArg1);
    apArg1->m0 = DAT_142e7fea8;
    return apArg1;
}
}   // namespace f4m_141df31f0

// @f4 0x141df3250
namespace f4m_141df3250 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141df3250(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141df3250

// @f4 0x141df32a0
namespace f4m_141df32a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141df32a0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df32a0

// @f4 0x141df3310
namespace f4m_141df3310 {
void FUN_141f77970(void* object);

void FUN_141df3310(void* object)
{
    if (object != 0)
        FUN_141f77970(object);
}
}   // namespace f4m_141df3310

// @f4 0x141df3330
namespace f4m_141df3330 {
// Empty stub: returns immediately without touching any state.
void FUN_141df3330() {
}
}   // namespace f4m_141df3330

// @f4 0x141df3340
namespace f4m_141df3340 {
// src: PC_PDB_2019 0x141df3340
class BSLookAtModifierBoneData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * BSLookAtModifierBoneData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141df3340

// @f4 0x141df3350
namespace f4m_141df3350 {
extern unsigned char DAT_14656fbe0[];

void* FUN_141df3350()
{
    return DAT_14656fbe0;
}
}   // namespace f4m_141df3350

// @f4 0x141df3360
namespace f4m_141df3360 {
extern unsigned char DAT_14656fb90[];

void* FUN_141df3360()
{
    return DAT_14656fb90;
}
}   // namespace f4m_141df3360

// @f4 0x141df3370
namespace f4m_141df3370 {
extern unsigned char DAT_14656fc60[];

void* FUN_141df3370()
{
    return DAT_14656fc60;
}
}   // namespace f4m_141df3370

// @f4 0x141df3380
namespace f4m_141df3380 {
// Empty stub: returns immediately without touching any state.
void FUN_141df3380() {
}
}   // namespace f4m_141df3380

// @f4 0x141df3390
namespace f4m_141df3390 {
void FUN_141df3390(int64_t argument1,int argument2)
{
  if ((argument1 != 0) && (argument2 != 0)) {
    *(uint64_t *)(argument1 + 0xa4) = 0;
    *(uint64_t *)(argument1 + 0xac) = 0;
  }
  return;
}
}   // namespace f4m_141df3390

// @f4 0x141df33c0
namespace f4m_141df33c0 {
// Empty stub: returns immediately without touching any state.
void FUN_141df33c0() {
}
}   // namespace f4m_141df33c0

// @f4 0x141df33d0
namespace f4m_141df33d0 {
extern uint8_t DAT_142e80e38[];
extern void FUN_1419c8290(void);

void FUN_141df33d0(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e80e38);
    if (argument2 != 0) {
      *(uint64_t *)((int64_t)argument1 + 0xc4) = 0;
      *(uint64_t *)((int64_t)argument1 + 0xcc) = 0;
    }
  }
  return;
}
}   // namespace f4m_141df33d0

// @f4 0x141df3420
namespace f4m_141df3420 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df3420(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df3420

// @f4 0x141df3430
namespace f4m_141df3430 {
// src: PC_PDB_2019 0x141df3430

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkpWheelFrictionConstraintData : public hkpConstraintData
{
public:
    hkpWheelFrictionConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xd0];
};

// src: PC_PDB_2019 0x141df3430
const void* FUN_141df3430()
{
    hkpWheelFrictionConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141df3430

// @f4 0x141df34a0
namespace f4m_141df34a0 {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

class hkpConstraintData {
public:
    hkpConstraintData(hkFinishLoadedObjectFlag f);
    virtual ~hkpConstraintData();

    void* m_memSizeAndRefCount;
    void* m_userData;
    void* m_unknown18;
};

class hkpWheelFrictionConstraintData : public hkpConstraintData {
public:
    struct Atoms {
    float m_unknown00;
    float m_unknown04;
    float m_unknown08;
    float m_unknown0C;
    float m_unknown10;
    float m_unknown14;
    float m_unknown18;
    float m_unknown1C;
    float m_unknown20;
    float m_unknown24;
    float m_unknown28;
    float m_unknown2C;
    float m_unknown30;
    float m_unknown34;
    float m_unknown38;
    float m_unknown3C;
    float m_unknown40;
    float m_unknown44;
    float m_unknown48;
    float m_unknown4C;
    float m_unknown50;
    float m_unknown54;
    float m_unknown58;
    float m_unknown5C;
    float m_unknown60;
    float m_unknown64;
    float m_unknown68;
    float m_unknown6C;
    float m_unknown70;
    float m_unknown74;
    float m_unknown78;
    float m_unknown7C;
    float m_unknown80;
    float m_unknown84;
    float m_unknown88;
    float m_unknown8C;
    float m_unknown90;
    float m_unknown94;
    float m_unknown98;
    float m_unknown9C;
    float m_unknownA0;
        float m_frictionImpulse[2];
        float m_slipImpulse[2];
    };

    hkpWheelFrictionConstraintData(hkFinishLoadedObjectFlag f);
    virtual ~hkpWheelFrictionConstraintData();

    Atoms m_atoms;
};

// src: PC_PDB_2019 0x141df34a0
hkpWheelFrictionConstraintData::hkpWheelFrictionConstraintData(hkFinishLoadedObjectFlag f) : hkpConstraintData(f) {
    if (f.m_finishing) {
        m_atoms.m_frictionImpulse[0] = 0.0f;
        m_atoms.m_frictionImpulse[1] = 0.0f;
        m_atoms.m_slipImpulse[0] = 0.0f;
        m_atoms.m_slipImpulse[1] = 0.0f;
    }
}
}   // namespace f4m_141df34a0

// @f4 0x141df3510
namespace f4m_141df3510 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141df3510(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141df3510

// @f4 0x141df3560
namespace f4m_141df3560 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141df3560(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df3560

// @f4 0x141df35e0
namespace f4m_141df35e0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_1418d8190(void* apThis);

void FUN_141df35e0(void* apThis)
{
	if (apThis)
		FUN_1418d8190(apThis);
}
}   // namespace f4m_141df35e0

// @f4 0x141df3600
namespace f4m_141df3600 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df3600(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df3600

// @f4 0x141df3610
namespace f4m_141df3610 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x98];
};

void FUN_1418d8190(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df3610()
{
    Result result;
    FUN_1418d8190(&result, 0);
    return result.value;
}
}   // namespace f4m_141df3610

// @f4 0x141df3810
namespace f4m_141df3810 {
// Does nothing (an empty override or callback).
void FUN_141df3810()
{
}
}   // namespace f4m_141df3810

// @f4 0x141df3820
namespace f4m_141df3820 {
// Does nothing (an empty override or callback).
void FUN_141df3820()
{
}
}   // namespace f4m_141df3820

// @f4 0x141df3830
namespace f4m_141df3830 {
// Does nothing (an empty override or callback).
void FUN_141df3830()
{
}
}   // namespace f4m_141df3830

// @f4 0x141df3840
namespace f4m_141df3840 {
// Does nothing (an empty override or callback).
void FUN_141df3840()
{
}
}   // namespace f4m_141df3840

// @f4 0x141df3850
namespace f4m_141df3850 {
// Does nothing (an empty override or callback).
void FUN_141df3850()
{
}
}   // namespace f4m_141df3850

// @f4 0x141df3860
namespace f4m_141df3860 {
// Does nothing (an empty override or callback).
void FUN_141df3860()
{
}
}   // namespace f4m_141df3860

// @f4 0x141df3870
namespace f4m_141df3870 {
// Does nothing (an empty override or callback).
void FUN_141df3870()
{
}
}   // namespace f4m_141df3870

// @f4 0x141df3880
namespace f4m_141df3880 {
// Does nothing (an empty override or callback).
void FUN_141df3880()
{
}
}   // namespace f4m_141df3880

// @f4 0x141df3890
namespace f4m_141df3890 {
// Does nothing (an empty override or callback).
void FUN_141df3890()
{
}
}   // namespace f4m_141df3890

// @f4 0x141df38a0
namespace f4m_141df38a0 {
// Does nothing (an empty override or callback).
void FUN_141df38a0()
{
}
}   // namespace f4m_141df38a0

// @f4 0x141df38b0
namespace f4m_141df38b0 {
// Marks the three 16-bit indexes of the constraint atom (+0x4, +0x6, +0x8) as unset (-1), when there is an atom.
void FUN_141df38b0(char* atom)
{
    if (atom) {
        int16_t unset = -1;
        *reinterpret_cast<int16_t*>(atom + 4) = unset;
        *reinterpret_cast<int16_t*>(atom + 6) = unset;
        *reinterpret_cast<int16_t*>(atom + 8) = unset;
    }
}
}   // namespace f4m_141df38b0

// @f4 0x141df38d0
namespace f4m_141df38d0 {
// Does nothing (an empty override or callback).
void FUN_141df38d0()
{
}
}   // namespace f4m_141df38d0

// @f4 0x141df38e0
namespace f4m_141df38e0 {
// Does nothing (an empty override or callback).
void FUN_141df38e0()
{
}
}   // namespace f4m_141df38e0

// @f4 0x141df38f0
namespace f4m_141df38f0 {
// Does nothing (an empty override or callback).
void FUN_141df38f0()
{
}
}   // namespace f4m_141df38f0

// @f4 0x141df3900
namespace f4m_141df3900 {
// Does nothing (an empty override or callback).
void FUN_141df3900()
{
}
}   // namespace f4m_141df3900

// @f4 0x141df3910
namespace f4m_141df3910 {
// Does nothing (an empty override or callback).
void FUN_141df3910()
{
}
}   // namespace f4m_141df3910

// @f4 0x141df3920
namespace f4m_141df3920 {
// Does nothing (an empty override or callback).
void FUN_141df3920()
{
}
}   // namespace f4m_141df3920

// @f4 0x141df3930
namespace f4m_141df3930 {
// Does nothing (an empty override or callback).
void FUN_141df3930()
{
}
}   // namespace f4m_141df3930

// @f4 0x141df3940
namespace f4m_141df3940 {
// Does nothing (an empty override or callback).
void FUN_141df3940()
{
}
}   // namespace f4m_141df3940

// @f4 0x141df3950
namespace f4m_141df3950 {
// Does nothing (an empty override or callback).
void FUN_141df3950()
{
}
}   // namespace f4m_141df3950

// @f4 0x141df3960
namespace f4m_141df3960 {
// Does nothing (an empty override or callback).
void FUN_141df3960()
{
}
}   // namespace f4m_141df3960

// @f4 0x141df3970
namespace f4m_141df3970 {
// Does nothing (an empty override or callback).
void FUN_141df3970()
{
}
}   // namespace f4m_141df3970

// @f4 0x141df3980
namespace f4m_141df3980 {
// Does nothing (an empty override or callback).
void FUN_141df3980()
{
}
}   // namespace f4m_141df3980

// @f4 0x141df3990
namespace f4m_141df3990 {
// Does nothing (an empty override or callback).
void FUN_141df3990()
{
}
}   // namespace f4m_141df3990

// @f4 0x141df39a0
namespace f4m_141df39a0 {
// Does nothing (an empty override or callback).
void FUN_141df39a0()
{
}
}   // namespace f4m_141df39a0

// @f4 0x141df39b0
namespace f4m_141df39b0 {
// Does nothing (an empty override or callback).
void FUN_141df39b0()
{
}
}   // namespace f4m_141df39b0

// @f4 0x141df39c0
namespace f4m_141df39c0 {
// Does nothing (an empty override or callback).
void FUN_141df39c0()
{
}
}   // namespace f4m_141df39c0

// @f4 0x141df39d0
namespace f4m_141df39d0 {
// Does nothing (an empty override or callback).
void FUN_141df39d0()
{
}
}   // namespace f4m_141df39d0

// @f4 0x141df39e0
namespace f4m_141df39e0 {
// Does nothing.
void FUN_141df39e0()
{
}
}   // namespace f4m_141df39e0

// @f4 0x141df39f0
namespace f4m_141df39f0 {
// Does nothing (an empty override or callback).
void FUN_141df39f0()
{
}
}   // namespace f4m_141df39f0

// @f4 0x141df3a00
namespace f4m_141df3a00 {
// Marks both 16-bit indexes of the constraint atom (+0x4 and +0x6) as unset (-1), when there is an atom.
void FUN_141df3a00(char* atom)
{
    if (atom) {
        int16_t unset = -1;
        *reinterpret_cast<int16_t*>(atom + 4) = unset;
        *reinterpret_cast<int16_t*>(atom + 6) = unset;
    }
}
}   // namespace f4m_141df3a00

// @f4 0x141df3a20
namespace f4m_141df3a20 {
// Does nothing (an empty override or callback).
void FUN_141df3a20()
{
}
}   // namespace f4m_141df3a20

// @f4 0x141df3a30
namespace f4m_141df3a30 {
// Does nothing (an empty override or callback).
void FUN_141df3a30()
{
}
}   // namespace f4m_141df3a30

// @f4 0x141df3a40
namespace f4m_141df3a40 {
// Does nothing (an empty override or callback).
void FUN_141df3a40()
{
}
}   // namespace f4m_141df3a40

// @f4 0x141df3a50
namespace f4m_141df3a50 {
// Does nothing (an empty override or callback).
void FUN_141df3a50()
{
}
}   // namespace f4m_141df3a50

// @f4 0x141df3a60
namespace f4m_141df3a60 {
// Does nothing (an empty override or callback).
void FUN_141df3a60()
{
}
}   // namespace f4m_141df3a60

// @f4 0x141df3a70
namespace f4m_141df3a70 {
// Does nothing (an empty override or callback).
void FUN_141df3a70()
{
}
}   // namespace f4m_141df3a70

// @f4 0x141df3a80
namespace f4m_141df3a80 {
// Does nothing (an empty override or callback).
void FUN_141df3a80()
{
}
}   // namespace f4m_141df3a80

// @f4 0x141df3a90
namespace f4m_141df3a90 {
// Does nothing (an empty override or callback).
void FUN_141df3a90()
{
}
}   // namespace f4m_141df3a90

// @f4 0x141df3aa0
namespace f4m_141df3aa0 {
// Does nothing (an empty override or callback).
void FUN_141df3aa0()
{
}
}   // namespace f4m_141df3aa0

// @f4 0x141df3ab0
namespace f4m_141df3ab0 {
// Sets both 16-bit indexes of the constraint atom (+0x4 and +0x6) to -1 (unset), when there is an atom.
void FUN_141df3ab0(char* atom)
{
    if (atom) {
        int16_t unset = -1;
        *reinterpret_cast<int16_t*>(atom + 4) = unset;
        *reinterpret_cast<int16_t*>(atom + 6) = unset;
    }
}
}   // namespace f4m_141df3ab0

// @f4 0x141df3ad0
namespace f4m_141df3ad0 {
// Does nothing (an empty override or callback).
void FUN_141df3ad0()
{
}
}   // namespace f4m_141df3ad0

// @f4 0x141df3ae0
namespace f4m_141df3ae0 {
// Does nothing (an empty override or callback).
void FUN_141df3ae0()
{
}
}   // namespace f4m_141df3ae0

// @f4 0x141df3af0
namespace f4m_141df3af0 {
// Does nothing (an empty override or callback).
void FUN_141df3af0()
{
}
}   // namespace f4m_141df3af0

// @f4 0x141df3b00
namespace f4m_141df3b00 {
// Does nothing (an empty override or callback).
void FUN_141df3b00()
{
}
}   // namespace f4m_141df3b00

// @f4 0x141df3b10
namespace f4m_141df3b10 {
// Does nothing (an empty override or callback).
void FUN_141df3b10()
{
}
}   // namespace f4m_141df3b10

// @f4 0x141df3b20
namespace f4m_141df3b20 {
// Does nothing (an empty override or callback).
void FUN_141df3b20()
{
}
}   // namespace f4m_141df3b20

// @f4 0x141df3b30
namespace f4m_141df3b30 {
// Does nothing (an empty override or callback).
void FUN_141df3b30()
{
}
}   // namespace f4m_141df3b30

// @f4 0x141df3b40
namespace f4m_141df3b40 {
// Does nothing (an empty override or callback).
void FUN_141df3b40()
{
}
}   // namespace f4m_141df3b40

// @f4 0x141df3b50
namespace f4m_141df3b50 {
// Does nothing (an empty override or callback).
void FUN_141df3b50()
{
}
}   // namespace f4m_141df3b50

// @f4 0x141df3b60
namespace f4m_141df3b60 {
// Does nothing (an empty override or callback).
void FUN_141df3b60()
{
}
}   // namespace f4m_141df3b60

// @f4 0x141df3b70
namespace f4m_141df3b70 {
// Does nothing (an empty override or callback).
void FUN_141df3b70()
{
}
}   // namespace f4m_141df3b70

// @f4 0x141df3b80
namespace f4m_141df3b80 {
// Does nothing (an empty override or callback).
void FUN_141df3b80()
{
}
}   // namespace f4m_141df3b80

// @f4 0x141df3b90
namespace f4m_141df3b90 {
// Does nothing (an empty override or callback).
void FUN_141df3b90()
{
}
}   // namespace f4m_141df3b90

// @f4 0x141df3ba0
namespace f4m_141df3ba0 {
// Does nothing (an empty override or callback).
void FUN_141df3ba0()
{
}
}   // namespace f4m_141df3ba0

// @f4 0x141df3bb0
namespace f4m_141df3bb0 {
// Does nothing (an empty override or callback).
void FUN_141df3bb0()
{
}
}   // namespace f4m_141df3bb0

// @f4 0x141df3bc0
namespace f4m_141df3bc0 {
// When there is an atom and the count is non-zero, clears its four 32-bit values at +0x14.
void FUN_141df3bc0(char* atom, int count)
{
    if (atom && count) {
        uint32_t* values = reinterpret_cast<uint32_t*>(atom + 0x14);
        values[0] = 0;
        values[1] = 0;
        values[2] = 0;
        values[3] = 0;
    }
}
}   // namespace f4m_141df3bc0

// @f4 0x141df3be0
namespace f4m_141df3be0 {
// Does nothing (an empty override or callback).
void FUN_141df3be0()
{
}
}   // namespace f4m_141df3be0

// @f4 0x141df3bf0
namespace f4m_141df3bf0 {
void* FUN_141df3bf0(void* value)
{
    return value;
}
}   // namespace f4m_141df3bf0

// @f4 0x141df3c00
namespace f4m_141df3c00 {
void* FUN_141df3c00(void* value)
{
    return value;
}
}   // namespace f4m_141df3c00

// @f4 0x141df3c10
namespace f4m_141df3c10 {
// Returns its second argument unchanged.
void* FUN_141df3c10(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3c10

// @f4 0x141df3c20
namespace f4m_141df3c20 {
// Returns its second argument unchanged.
void* FUN_141df3c20(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3c20

// @f4 0x141df3c30
namespace f4m_141df3c30 {
// Returns its second argument unchanged.
void* FUN_141df3c30(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3c30

// @f4 0x141df3c40
namespace f4m_141df3c40 {
// Returns its second argument unchanged.
void* FUN_141df3c40(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3c40

// @f4 0x141df3c50
namespace f4m_141df3c50 {
// Returns its second argument unchanged.
void* FUN_141df3c50(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3c50

// @f4 0x141df3c60
namespace f4m_141df3c60 {
// Returns its second argument unchanged.
void* FUN_141df3c60(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3c60

// @f4 0x141df3c70
namespace f4m_141df3c70 {
// Returns its second argument unchanged.
void* FUN_141df3c70(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3c70

// @f4 0x141df3c80
namespace f4m_141df3c80 {
void* FUN_141df3c80(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3c80

// @f4 0x141df3c90
namespace f4m_141df3c90 {
void* FUN_141df3c90(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3c90

// @f4 0x141df3ca0
namespace f4m_141df3ca0 {
// Returns its second argument unchanged.
void* FUN_141df3ca0(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3ca0

// @f4 0x141df3cb0
namespace f4m_141df3cb0 {
void* FUN_141df3cb0(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3cb0

// @f4 0x141df3cc0
namespace f4m_141df3cc0 {
void* FUN_141df3cc0(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3cc0

// @f4 0x141df3cd0
namespace f4m_141df3cd0 {
void* FUN_141df3cd0(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3cd0

// @f4 0x141df3ce0
namespace f4m_141df3ce0 {
// Returns its second argument unchanged.
void* FUN_141df3ce0(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3ce0

// @f4 0x141df3cf0
namespace f4m_141df3cf0 {
void* FUN_141df3cf0(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3cf0

// @f4 0x141df3d00
namespace f4m_141df3d00 {
void* FUN_141df3d00(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d00

// @f4 0x141df3d10
namespace f4m_141df3d10 {
void* FUN_141df3d10(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d10

// @f4 0x141df3d20
namespace f4m_141df3d20 {
// Returns its second argument unchanged.
void* FUN_141df3d20(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3d20

// @f4 0x141df3d30
namespace f4m_141df3d30 {
void* FUN_141df3d30(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d30

// @f4 0x141df3d40
namespace f4m_141df3d40 {
void* FUN_141df3d40(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d40

// @f4 0x141df3d50
namespace f4m_141df3d50 {
void* FUN_141df3d50(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d50

// @f4 0x141df3d60
namespace f4m_141df3d60 {
// Returns its second argument unchanged.
void* FUN_141df3d60(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3d60

// @f4 0x141df3d70
namespace f4m_141df3d70 {
void* FUN_141df3d70(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d70

// @f4 0x141df3d80
namespace f4m_141df3d80 {
void* FUN_141df3d80(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d80

// @f4 0x141df3d90
namespace f4m_141df3d90 {
void* FUN_141df3d90(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d90

// @f4 0x141df3da0
namespace f4m_141df3da0 {
// Returns its second argument unchanged.
void* FUN_141df3da0(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3da0

// @f4 0x141df3db0
namespace f4m_141df3db0 {
void* FUN_141df3db0(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3db0

// @f4 0x141df3dc0
namespace f4m_141df3dc0 {
void* FUN_141df3dc0(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3dc0

// @f4 0x141df3dd0
namespace f4m_141df3dd0 {
// Returns its second argument unchanged.
void* FUN_141df3dd0(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3dd0

// @f4 0x141df3de0
namespace f4m_141df3de0 {
extern char DAT_146570640;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141df3de0() const;
};

const void* BGSProcedureRangeExecState::FUN_141df3de0() const
{
    return &DAT_146570640;
}
}   // namespace f4m_141df3de0

// @f4 0x141df3df0
namespace f4m_141df3df0 {
void FUN_1417382f0(void* object);

// Hands the object to FUN_1417382f0 unless it is null.
void FUN_141df3df0(void* object)
{
    if (object) {
        FUN_1417382f0(object);
    }
}
}   // namespace f4m_141df3df0

// @f4 0x141df3e10
namespace f4m_141df3e10 {
struct Object_141df3e10
{
    virtual void Call(uint32_t flags); // slot 0

    void FUN_141df3e10();
};

// Calls virtual function 0 with 0.
void Object_141df3e10::FUN_141df3e10()
{
    Call(0);
}
}   // namespace f4m_141df3e10

// @f4 0x141df3e20
namespace f4m_141df3e20 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x58];
};

void FUN_1417382f0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df3e20()
{
    Result result;
    FUN_1417382f0(&result, 0);
    return result.value;
}
}   // namespace f4m_141df3e20

// @f4 0x141df3ef0
namespace f4m_141df3ef0 {
// Does nothing (an empty override or callback).
void FUN_141df3ef0()
{
}
}   // namespace f4m_141df3ef0

// @f4 0x141df3f40
namespace f4m_141df3f40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df3f40(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df3f40

// @f4 0x141df3f50
namespace f4m_141df3f50 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e84318[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void FUN_1414b01b0(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141df3f50 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* FUN_141df3f50()
{
    ConstraintSet141df3f50 object;
    object.vftable = DAT_142e842b8;
    FUN_1414b01b0(object.name, 0);
    return DAT_142e84318;
}
}   // namespace f4m_141df3f50

// @f4 0x141df3fc0
namespace f4m_141df3fc0 {
// The default constructor of hclAntiPinchConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (19).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df3fc0 {
    NameString_141df3fc0() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df3fc0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    hclAntiPinchConstraintSet();
    virtual ~hclAntiPinchConstraintSet();
};

hclAntiPinchConstraintSet::hclAntiPinchConstraintSet()
{
    type = 19;
}
}   // namespace f4m_141df3fc0
