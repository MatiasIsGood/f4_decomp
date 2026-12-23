// src/f4staging/f4blk_141cf0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>

// @f4 0x141cfd040
namespace f4m_141cfd040 {
class NiRTTI;
class BSWArray;
extern const NiRTTI DAT_14609bed0;

// src: RTTI identifies the receiver of FUN_141cfd040. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSWArray_GetRTTI(const BSWArray*)
{
    return &DAT_14609bed0;
}
}   // namespace f4m_141cfd040

// @f4 0x141cfd050
namespace f4m_141cfd050 {
extern char DAT_14609bee0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141cfd050() const;
};

const void* BGSProcedureRangeExecState::FUN_141cfd050() const
{
    return &DAT_14609bee0;
}
}   // namespace f4m_141cfd050

// @f4 0x141cfd060
namespace f4m_141cfd060 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);

// Stand-in for the shape base class; its constructor is FUN_141cc2c50.
class BSMultiBoundShape_FUN_141cc2c50
{
public:
    BSMultiBoundShape_FUN_141cc2c50() throw();
    virtual ~BSMultiBoundShape_FUN_141cc2c50();

    char pad08[0x18 - 0x8];
};

void FUN_141cc2c20(void* source, void* clone, void* arg) throw();   // copies the base part

struct NiPoint3_141cfd060
{
    float x, y, z;
    NiPoint3_141cfd060& operator=(const NiPoint3_141cfd060& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

// src: RTTI (class name)
class BSMultiBoundCapsule : public BSMultiBoundShape_FUN_141cc2c50
{
public:
    BSMultiBoundCapsule() throw() {}
    virtual ~BSMultiBoundCapsule();
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual BSMultiBoundCapsule* Clone(void* arg);      // slot 26

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    NiPoint3_141cfd060 pointA;   // 0x18
    NiPoint3_141cfd060 pointB;   // 0x24
    float radius;                // 0x30
};

BSMultiBoundCapsule* BSMultiBoundCapsule::Clone(void* arg)
{
    BSMultiBoundCapsule* clone = new BSMultiBoundCapsule();
    FUN_141cc2c20(this, clone, arg);
    clone->pointA = pointA;
    clone->pointB = pointB;
    clone->radius = radius;
    return clone;
}
}   // namespace f4m_141cfd060

// @f4 0x141cfd120
namespace f4m_141cfd120 {
// BSMultiBoundShape::CopyMembers (src: PDB 1.10.155)
void FUN_141cc2c20(void* thisPtr, void* pDest, void* arCloneData);

struct NiCloningProcess;  // src: PDB 1.10.155

struct BSMultiBoundShape  // src: PDB 1.10.155
{
    char reserved[0x18];
};

struct BSMultiBoundCapsule  // src: PDB 1.10.155
{
    BSMultiBoundShape base;
    NiPoint3 PointA;
    NiPoint3 PointB;
    float Radius;
};

// BSMultiBoundCapsule::CopyMembers (src: PDB 1.10.155)
void FUN_141cfd120(BSMultiBoundCapsule* thisPtr, BSMultiBoundCapsule* pDest, NiCloningProcess* arCloneData)
{
    FUN_141cc2c20(thisPtr, pDest, arCloneData);
    pDest->PointA = thisPtr->PointA;
    pDest->PointB = thisPtr->PointB;
    pDest->Radius = thisPtr->Radius;
}
}   // namespace f4m_141cfd120

// @f4 0x141cfd170
namespace f4m_141cfd170 {
extern "C" void FUN_141cc2bb0(void* self);
extern "C" void FUN_141b8f960(void* self, void* src);

struct Cls_141cfd170 {
    uint8_t unk00[0x18];
    uint8_t unk18[0xc];
    uint8_t unk24[0xc];
    uint8_t unk30[0x8];
};

struct Cls_141cfd170_arg {
    uint8_t unk00[0x398];
    void* ptr398;
};

extern "C" void FUN_141cfd170(Cls_141cfd170* self, Cls_141cfd170_arg* arg)
{
    FUN_141cc2bb0(self);
    FUN_141b8f960(self->unk18, arg);
    FUN_141b8f960(self->unk24, arg);
    void* p = arg->ptr398;
    void** vtbl = *reinterpret_cast<void***>(p);
    uint64_t r = reinterpret_cast<uint64_t (__fastcall*)(void*, void*, uint32_t)>(vtbl[5])(p, self->unk30, 4);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(p) + 8) += r;
}
}   // namespace f4m_141cfd170

// @f4 0x141cfd1d0
namespace f4m_141cfd1d0 {
void FUN_141cc2bc0();

void FUN_141cfd1d0(void)
{
    FUN_141cc2bc0();
    return;
}
}   // namespace f4m_141cfd1d0

// @f4 0x141cfd1e0
namespace f4m_141cfd1e0 {
unsigned char FUN_141cc2bd0();

bool FUN_141cfd1e0()
{
    unsigned char result = FUN_141cc2bd0();
    return result != 0;
}
}   // namespace f4m_141cfd1e0

// @f4 0x141cfd200
namespace f4m_141cfd200 {
uint64_t FUN_141cc2bf0();
uint64_t FUN_141b8f9f0(uint64_t, uint64_t);
class DispatchInterface141cfd200_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141cfd200(uint64_t arg1, uint64_t arg2)
{
    FUN_141cc2bf0();
    FUN_141b8f9f0(arg1 + 0x18, arg2);
    FUN_141b8f9f0(arg1 + 0x24, arg2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141cfd200_44*>(value4)->Invoke(arg1 + 0x30, 4);
    *reinterpret_cast<uint64_t*>(value4 + 0x8) = (*reinterpret_cast<const uint64_t*>(value4 + 0x8) + callResult4);
    return callResult4;
}
}   // namespace f4m_141cfd200

// @f4 0x141cfd2f0
namespace f4m_141cfd2f0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e34368[];
void FUN_141b0f450(void*, void*);
void FUN_141cc2c50(Result1*);

Result1* FUN_141cfd2f0()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	FUN_141cc2c50(r1);
	r1->pVtable = DAT_142e34368;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cfd2f0

// @f4 0x141cfd360
namespace f4m_141cfd360 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141cc2c50(ConstructedObject* object);

extern const char DAT_142e34368;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141cfd360(ConstructedObject* object)
{
    FUN_141cc2c50(object);
    object->vtable = &DAT_142e34368;
    return object;
}
}   // namespace f4m_141cfd360

// @f4 0x141cfd390
namespace f4m_141cfd390 {
class BSMultiBoundCapsule;

unsigned int FUN_141cfd390(const BSMultiBoundCapsule*)
{
    return 0x4u;
}
}   // namespace f4m_141cfd390

// @f4 0x141cfd3a0
namespace f4m_141cfd3a0 {
class BSMultiBoundCapsule;

int FUN_141cfd3a0(const BSMultiBoundCapsule*)
{
    return 0;
}
}   // namespace f4m_141cfd3a0

// @f4 0x141cfd3b0
namespace f4m_141cfd3b0 {
class Target_141cfd3b0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
};

struct Object_141cfd3b0 {
    char unk00[0x18];
    Target_141cfd3b0* target;  // 18
};

// src: reasoned; vtable slot 40 of the object target, returning 0 (a visitor). Name unknown.
int FUN_141cfd3b0(void* unused, const Object_141cfd3b0* object)
{
    object->target->Slot40();
    return 0;
}
}   // namespace f4m_141cfd3b0

// @f4 0x141cfd3d0
namespace f4m_141cfd3d0 {
class BSMultiBoundCapsule;

bool FUN_141cfd3d0(const BSMultiBoundCapsule*)
{
    return false;
}
}   // namespace f4m_141cfd3d0

// @f4 0x141cfd3e0
namespace f4m_141cfd3e0 {
class BSMultiBoundCapsule;

bool FUN_141cfd3e0(const BSMultiBoundCapsule*)
{
    return false;
}
}   // namespace f4m_141cfd3e0

// @f4 0x141cfd3f0
namespace f4m_141cfd3f0 {
class BSMultiBoundCapsule;

void FUN_141cfd3f0(BSMultiBoundCapsule*)
{
}
}   // namespace f4m_141cfd3f0

// @f4 0x141cfd400
namespace f4m_141cfd400 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e34368[];
void FUN_141b0f450(void*, void*);
void FUN_141cc2c50(Result1*);

Result1* FUN_141cfd400()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	FUN_141cc2c50(r1);
	r1->pVtable = DAT_142e34368;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cfd400

// @f4 0x141cfd490
namespace f4m_141cfd490 {
extern volatile long DAT_145c08e70;
extern const void* const DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSMultiBoundCapsule; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSMultiBoundCapsule(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141cfd490

// @f4 0x141cfd4f0
namespace f4m_141cfd4f0 {
class NiRTTI;
class BSMultiBoundCapsule;
extern const NiRTTI DAT_14609bee8;

// src: RTTI identifies the receiver of FUN_141cfd4f0. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundCapsule_GetRTTI(const BSMultiBoundCapsule*)
{
    return &DAT_14609bee8;
}
}   // namespace f4m_141cfd4f0

// @f4 0x141cfd500
namespace f4m_141cfd500 {
// movss xmm0, dword ptr [rcx + 0x30]. // src: reasoned name

float FUN_141cfd500(void* self, void* a2)
{
    return *(float*)((char*)self + 0x30);
}
}   // namespace f4m_141cfd500

// @f4 0x141cfd510
namespace f4m_141cfd510 {
// lea rax, [rcx + 0x18]. // src: reasoned name

void* FUN_141cfd510(void* self)
{
    return (char*)self + 0x18;
}
}   // namespace f4m_141cfd510

// @f4 0x141cfd520
namespace f4m_141cfd520 {
// lea rax, [rcx + 0x24]. // src: reasoned name

void* FUN_141cfd520(void* self)
{
    return (char*)self + 0x24;
}
}   // namespace f4m_141cfd520

// @f4 0x141cfd530
namespace f4m_141cfd530 {
// movss xmm0, dword ptr [rcx + 0x30]. // src: reasoned name

float FUN_141cfd530(void* self, void* a2)
{
    return *(float*)((char*)self + 0x30);
}
}   // namespace f4m_141cfd530

// @f4 0x141cfd540
namespace f4m_141cfd540 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void FUN_141cfd540(TargetStruct* dest, SourceStruct* src)
{
    dest->unk18 = src->unk00;
    dest->unk1c = src->unk04;
    dest->unk20 = src->unk08;
}
}   // namespace f4m_141cfd540

// @f4 0x141cfd560
namespace f4m_141cfd560 {
// Copies three 32-bit words from the source record into the object at offset 0x24.
void FUN_141cfd560(void* self, const void* src)
{
    const uint32_t* s = static_cast<const uint32_t*>(src);
    uint32_t* d = reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x24);
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}
}   // namespace f4m_141cfd560

// @f4 0x141cfd580
namespace f4m_141cfd580 {
// movss dword ptr [rcx + 0x30], xmm1. // src: reasoned name

void FUN_141cfd580(void* self, float a1)
{
    *(float*)((char*)self + 0x30) = a1;
}
}   // namespace f4m_141cfd580

// @f4 0x141cfd590
namespace f4m_141cfd590 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e34508[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void FUN_141c65180(void* mem);
void FUN_141c64e00(void* self, void* prop, void* arg);
}

struct _141cfd590_Tls {
    uint32_t prev;
    _141cfd590_Tls(uint32_t v) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = v;
    }
    ~_141cfd590_Tls() {
        DAT_146a8c9c0 = prev;
    }
};

struct _141cfd590_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141cfd590(void* self, void* arg) {
    _141cfd590_Tls guard(0x3b);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _141cfd590_Obj* obj = (_141cfd590_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x38, 0, false);
    if (obj) {
        FUN_141c65180(obj);
        obj->vtbl = DAT_142e34508;
    } else {
        obj = 0;
    }
    FUN_141c64e00(self, obj, arg);
    return obj;
}
}   // namespace f4m_141cfd590

// @f4 0x141cfd670
namespace f4m_141cfd670 {
uint64_t FUN_141c64e40();
class DispatchInterface141cfd670_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141cfd670(uint64_t arg1, uint64_t arg2)
{
    FUN_141c64e40();
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0x1f40;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141cfd670_33*>(value3)->Invoke(arg1 + 0x30, 4);
    *reinterpret_cast<uint64_t*>(value3 + 0x8) = (*reinterpret_cast<const uint64_t*>(value3 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace f4m_141cfd670

// @f4 0x141cfd6c0
namespace f4m_141cfd6c0 {
void FUN_141c64ee0();

void FUN_141cfd6c0(void)
{
    FUN_141c64ee0();
    return;
}
}   // namespace f4m_141cfd6c0

// @f4 0x141cfd6d0
namespace f4m_141cfd6d0 {
void FUN_141c64f10();

void FUN_141cfd6d0(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_141cfd6d0

// @f4 0x141cfd6e0
namespace f4m_141cfd6e0 {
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

// A record with a 4-byte field at +0x30.  src: reasoned name
struct Record {
    char unknown000[0x30];
    uint32_t value;

    void FUN_141cfd6e0(File* file);
};

void FUN_141c64f60(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141cfd6e0(File* file)
{
    FUN_141c64f60(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141cfd6e0

// @f4 0x141cfd780
namespace f4m_141cfd780 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e34508[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141c65180(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoTag_141cfd780 {
    uint32_t prev;
    AutoTag_141cfd780(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_141cfd780() {
        DAT_146a8c9c0 = prev;
    }
};

struct CreatedObj_141cfd780 {
    void* vtbl;
};

static inline void* GetMemMgr_141cfd780() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a BSPSysStripUpdateModifier instance under TLS tag 0x3b.
// src: reasoned name
void* Create_BSPSysStripUpdateModifier_141cfd780()
{
    AutoTag_141cfd780 guard(0x3b);
    CreatedObj_141cfd780* obj = (CreatedObj_141cfd780*)FUN_141b0efd0(GetMemMgr_141cfd780(), 0x38, 0, false);
    if (obj) {
        FUN_141c65180(obj);
        obj->vtbl = DAT_142e34508;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141cfd780

// @f4 0x141cfd8b0
namespace f4m_141cfd8b0 {
// src: reasoned layout. The strip particle data the modifier updates (its active particle count at +0x14).
struct StripParticleData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t activeCount;  // 14
};

float FUN_141c7df40(StripParticleData* data, uint16_t index);  // the time of the particle's last strip point
void FUN_141c7d930(StripParticleData* data, uint16_t index, float time, void* system, void* transform);  // adds a strip point

// src: RTTI (.?AVBSPSysStripUpdateModifier@@); fields from this function
class BSPSysStripUpdateModifier {
public:
    virtual ~BSPSysStripUpdateModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    float updateDelta;  // 30
};

// src: RTTI (slot 40 of BSPSysStripUpdateModifier's vtable) and a reasoned name. Adds a new strip point to every
// active particle whose last point is older than the update interval.
bool Update(BSPSysStripUpdateModifier* modifier, float time, StripParticleData* data, void* system, void* unused,
            void* transform)
{
    int count = data->activeCount;
    for (uint16_t i = 0; i < count; ++i) {
        if (time - FUN_141c7df40(data, i) > modifier->updateDelta) {
            FUN_141c7d930(data, i, time, system, transform);
        }
    }
    return true;
}
}   // namespace f4m_141cfd8b0

// @f4 0x141cfd950
namespace f4m_141cfd950 {
// Initializes a particle of strip particle data: the data's own initialization of that point.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

class NiPoint3;

// src: RTTI (NiPSysData)
class NiPSysData : public NiObject
{
};

// src: RTTI (BSStripPSysData)
class BSStripPSysData : public NiPSysData
{
public:
    void FUN_141c7d8b0(uint16_t particle);   // initializes a point of the strip
};

// src: RTTI (BSPSysStripUpdateModifier)
class BSPSysStripUpdateModifier : public NiObject
{
public:
    void FUN_141cfd950(NiPSysData* data, uint16_t particle, NiPoint3*);
};

void BSPSysStripUpdateModifier::FUN_141cfd950(NiPSysData* data, uint16_t particle, NiPoint3*)
{
    static_cast<BSStripPSysData*>(data)->FUN_141c7d8b0(particle);
}
}   // namespace f4m_141cfd950

// @f4 0x141cfd970
namespace f4m_141cfd970 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e34508[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141cfd970();
};
// Base class constructor.
void FUN_141c65180(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141cfd970()
{
    FUN_141c65180(this);
    vftable = DAT_142e34508;
    return this;
}
}   // namespace f4m_141cfd970

// @f4 0x141cfd9a0
namespace f4m_141cfd9a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cfd780();

void FUN_141cfd9a0(void)
{
    FUN_141cfd780();
    return;
}
}   // namespace f4m_141cfd9a0

// @f4 0x141cfd9b0
namespace f4m_141cfd9b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141c65250(void* object);

// src: RTTI (BSPSysStripUpdateModifier, vtable slot 0 is its scalar deleting destructor)
class BSPSysStripUpdateModifier
{
public:
	virtual ~BSPSysStripUpdateModifier() { FUN_141c65250(this); }

	void* FUN_141cfd9b0(unsigned int flags);
};

void* BSPSysStripUpdateModifier::FUN_141cfd9b0(unsigned int flags)
{
	this->BSPSysStripUpdateModifier::~BSPSysStripUpdateModifier();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141cfd9b0

// @f4 0x141cfda10
namespace f4m_141cfda10 {
struct NiRTTI;
extern const NiRTTI DAT_14609bef8;

class BSPSysStripUpdateModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysStripUpdateModifier::GetRTTI() const
{
    return &DAT_14609bef8;
}
}   // namespace f4m_141cfda10

// @f4 0x141cfdb20
namespace f4m_141cfdb20 {
struct CopyableRecord141cfdb20
{
    char base[0x30];
    int values[7];
};

void FUN_141c64e00(CopyableRecord141cfdb20* source, CopyableRecord141cfdb20* dest);

// src: reasoned name (base copy, then copies its seven own values)
void FUN_141cfdb20(CopyableRecord141cfdb20* source, CopyableRecord141cfdb20* dest)
{
    FUN_141c64e00(source, dest);
    dest->values[0] = source->values[0];
    dest->values[1] = source->values[1];
    dest->values[2] = source->values[2];
    dest->values[3] = source->values[3];
    dest->values[4] = source->values[4];
    dest->values[5] = source->values[5];
    dest->values[6] = source->values[6];
}
}   // namespace f4m_141cfdb20

// @f4 0x141cfdb70
namespace f4m_141cfdb70 {
extern "C" void FUN_141c64e40(void* self);

struct Cls_141cfdb70 {
    uint8_t unk00[0x30];
    uint32_t u30;
    uint32_t u34;
    uint32_t u38;
    uint32_t u3c;
    uint32_t u40;
    uint32_t u44;
    uint32_t u48;
};

struct Vtbl_141cfdb70 {
    uint8_t unk00[0x28];
    void* (__fastcall* fn28)(void* self, void* dest, uint32_t size);
};

struct Obj_141cfdb70 {
    Vtbl_141cfdb70* vtable;
    uint64_t unk08;
};

struct Ctx_141cfdb70 {
    uint8_t unk00[0x398];
    Obj_141cfdb70* obj;
};

extern "C" void FUN_141cfdb70(Cls_141cfdb70* self, Ctx_141cfdb70* ctx)
{
    FUN_141c64e40(self);
    Obj_141cfdb70* obj = ctx->obj;
    void* r = obj->vtable->fn28(obj, &self->u30, 4);
    obj->unk08 += reinterpret_cast<uint64_t>(r);
    obj = ctx->obj;
    r = obj->vtable->fn28(obj, &self->u34, 4);
    obj->unk08 += reinterpret_cast<uint64_t>(r);
    obj = ctx->obj;
    r = obj->vtable->fn28(obj, &self->u38, 4);
    obj->unk08 += reinterpret_cast<uint64_t>(r);
    obj = ctx->obj;
    r = obj->vtable->fn28(obj, &self->u3c, 4);
    obj->unk08 += reinterpret_cast<uint64_t>(r);
    obj = ctx->obj;
    r = obj->vtable->fn28(obj, &self->u40, 4);
    obj->unk08 += reinterpret_cast<uint64_t>(r);
    obj = ctx->obj;
    r = obj->vtable->fn28(obj, &self->u44, 4);
    obj->unk08 += reinterpret_cast<uint64_t>(r);
    obj = ctx->obj;
    r = obj->vtable->fn28(obj, &self->u48, 4);
    obj->unk08 += reinterpret_cast<uint64_t>(r);
}
}   // namespace f4m_141cfdb70

// @f4 0x141cfdc80
namespace f4m_141cfdc80 {
void FUN_141c64ee0();

void FUN_141cfdc80(void)
{
    FUN_141c64ee0();
    return;
}
}   // namespace f4m_141cfdc80

// @f4 0x141cfdc90
namespace f4m_141cfdc90 {
extern "C" bool FUN_141c64f10(void* self, void* stream);
// src: PC_PDB_2019 0x141cfdc90
bool FUN_141cfdc90(void* self, void* stream) { return FUN_141c64f10(self, stream); }
}   // namespace f4m_141cfdc90

// @f4 0x141cfdca0
namespace f4m_141cfdca0 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback6)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback7)(uint64_t, uint64_t, uint64_t);
void FUN_141c64f60();

void FUN_141cfdca0(int64_t argument1,int64_t argument2)



{

  int64_t *value1;

  int64_t value2;

  

  FUN_141c64f60();

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x30), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x34), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x38), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x3c), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x40), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback6*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x44), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback7*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x48), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  return;

}
}   // namespace f4m_141cfdca0

// @f4 0x141cfde40
namespace f4m_141cfde40 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e34678[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141c65180(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoTag_141cfde40 {
    uint32_t prev;
    AutoTag_141cfde40(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_141cfde40() {
        DAT_146a8c9c0 = prev;
    }
};

struct CreatedObj_141cfde40 {
    void* vtbl;
};

static inline void* GetMemMgr_141cfde40() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a BSPSysSubTexModifier instance under TLS tag 0x3b.
// src: reasoned name
void* Create_BSPSysSubTexModifier_141cfde40()
{
    AutoTag_141cfde40 guard(0x3b);
    CreatedObj_141cfde40* obj = (CreatedObj_141cfde40*)FUN_141b0efd0(GetMemMgr_141cfde40(), 0x50, 0, false);
    if (obj) {
        FUN_141c65180(obj);
        obj->vtbl = DAT_142e34678;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141cfde40

// @f4 0x141cfdef0
namespace f4m_141cfdef0 {
extern "C" void* FUN_141b41d40(void* self, const char* str);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141c651d0(void* self, void* name, uint32_t flags);
extern "C" uint8_t DAT_142e34678[];

struct Cls_141cfdef0 {
    void* vftable;
    uint8_t unk08[0x28];
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
    float unk48;
};

extern "C" Cls_141cfdef0* FUN_141cfdef0(Cls_141cfdef0* self, const char* name, float a, float b,
                                        float c, float d, float e, float f, float g)
{
    uint8_t buf[8];
    void* str = FUN_141b41d40(buf, name);
    FUN_141c651d0(self, str, 0xbb8);
    FUN_141b41e60(buf);
    self->vftable = DAT_142e34678;
    self->unk30 = a;
    self->unk34 = b;
    self->unk38 = c;
    self->unk3c = d;
    self->unk40 = e;
    self->unk44 = f;
    self->unk48 = g;
    return self;
}
}   // namespace f4m_141cfdef0
