// src/f4staging/f4blk_141c30000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x141c31050
namespace f4m_141c31050 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
    int m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142e1d818[];
extern unsigned char DAT_1438cc980[];
Object2* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*, int, int);
void* FUN_141b94ee0(Object2*);
void* FUN_141c2ff80(void*, void*, int, int);

void FUN_141c31050(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    if (apArg3 != 0)
    {
        if (apArg1->m28 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00, apArg3, apArg4);
            }
            Object2* result2 = (Object2*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x28, 0, 0));
            Object2* value5;
            if (result2 != 0)
            {
                FUN_141b94ee0(result2);
                result2->m10 = 0;
                result2->m0 = DAT_142e1d818;
                result2->m18 = 0;
                result2->m20 = 0;
                result2->m24 = 0;
                value5 = result2;
            }
            else
            {
                value5 = 0;
            }
            if ((void*)apArg1->m28 != (void*)value5)
            {
                Object3* value7 = apArg1->m28;
                if (value5 != 0)
                {
                    void* value6 = apArg1->m28;
                    _InterlockedIncrement((long*)&value5->m8);
                    value7 = (Object3*)value6;
                }
                apArg1->m28 = (Object3*)value5;
                if (value7 != 0)
                {
                    long count0 = _InterlockedDecrement((long*)&value7->m8);
                    if (count0 == 0)
                    {
                        value7->vf1();
                    }
                }
            }
        }
        FUN_141c2ff80(apArg1->m28, apArg2, apArg3, apArg4);
        apArg1->m30 = 0;
        return;
    }
    if (apArg1->m28 != 0)
    {
        FUN_141c2ff80(apArg1->m28, 0, 0, 0);
    }
}
}   // namespace f4m_141c31050

// @f4 0x141c31170
namespace f4m_141c31170 {
extern "C" void FUN_141b41d40(void* a, void* b);
extern "C" void FUN_142936bcc(void* a);
extern "C" void FUN_141c3f390(void* self, void* b);
extern "C" uint32_t DAT_1458d4178;
extern "C" char DAT_1458d4170;
extern "C" char DAT_142c4bb83;
extern "C" char DAT_142b57d10;

struct Cls_141c31170 {
    uint8_t unk00[0x20];
    void* ptr20;
};

extern "C" void FUN_141c31170(Cls_141c31170* self, void* arg)
{
    self->ptr20 = arg;
    uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4178 = flags | 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }
    FUN_141c3f390(self, &DAT_1458d4170);
}
}   // namespace f4m_141c31170

// @f4 0x141c31370
namespace f4m_141c31370 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x48];
	unsigned char u48;
};

struct Arg1
{
	char pad00[0x48];
	unsigned char u48;
};

void FUN_141c298c0();

void FUN_141c31370(Object* apThis, Arg1* apArg1)
{
	FUN_141c298c0();
	unsigned char v0 = apThis->u48;
	apArg1->u48 = (unsigned char)v0;
}
}   // namespace f4m_141c31370

// @f4 0x141c313a0
namespace f4m_141c313a0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 1-byte field at +0x48.  src: reasoned name
struct Record {
    char unknown000[0x48];
    uint8_t value;

    void FUN_141c313a0(File* file);
};

void FUN_141c29a90(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c313a0(File* file)
{
    FUN_141c29a90(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 1);
}
}   // namespace f4m_141c313a0

// @f4 0x141c313f0
namespace f4m_141c313f0 {
void FUN_141c29d10();

void FUN_141c313f0(void)
{
    FUN_141c29d10();
    return;
}
}   // namespace f4m_141c313f0

// @f4 0x141c31400
namespace f4m_141c31400 {
void FUN_141c29d20();

void FUN_141c31400(void)
{
    FUN_141c29d20();
    return;
}
}   // namespace f4m_141c31400

// @f4 0x141c31410
namespace f4m_141c31410 {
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

// A record with a 1-byte field at +0x48.  src: reasoned name
struct Record {
    char unknown000[0x48];
    uint8_t value;

    void FUN_141c31410(File* file);
};

void FUN_141c29da0(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c31410(File* file)
{
    FUN_141c29da0(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 1);
}
}   // namespace f4m_141c31410

// @f4 0x141c31460
namespace f4m_141c31460 {
// Equal when the base comparison holds and the two values match.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator : public NiObject
{
public:
    bool FUN_141c29f70(NiObject* object);   // NiBlendInterpolator::IsEqual, the base class's own

    unsigned char unknown010[0x38];
};

// src: RTTI (NiBlendBoolInterpolator); the value named in our own words.
class NiBlendBoolInterpolator : public NiBlendInterpolator
{
public:
    bool FUN_141c31460(NiObject* object);

    bool value;
};

bool NiBlendBoolInterpolator::FUN_141c31460(NiObject* object)
{
    if (!NiBlendInterpolator::FUN_141c29f70(object))
        return false;
    NiBlendBoolInterpolator* other = static_cast<NiBlendBoolInterpolator*>(object);
    if (value != other->value)
        return false;
    return true;
}
}   // namespace f4m_141c31460

// @f4 0x141c314a0
namespace f4m_141c314a0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_142e1f308;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBlendBoolInterpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiBlendInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiBlendInterpolator();

private:
    char interpolatorState[56];
};

class NiBlendBoolInterpolator : public NiBlendInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBlendBoolInterpolator();

private:
    NiBlendBoolInterpolator() : m_bBoolValue(DAT_142e1f308) {}

    unsigned char m_bBoolValue;
};

// src: PC_PDB_2019 0x141c314a0
NiObject* NiBlendBoolInterpolator::CreateObject()
{
    AutoMemContext context(kBlendBoolInterpolator);
    return new NiBlendBoolInterpolator;
}
}   // namespace f4m_141c314a0

// @f4 0x141c31560
namespace f4m_141c31560 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned char u48;
};

extern unsigned char DAT_142e1f308;
extern void* DAT_142e1f968[];
void FUN_141c2a960();

Object* FUN_141c31560(Object* apThis)
{
	FUN_141c2a960();
	apThis->pVtable = DAT_142e1f968;
	apThis->u48 = (unsigned char)DAT_142e1f308;
	return apThis;
}
}   // namespace f4m_141c31560

// @f4 0x141c31650
namespace f4m_141c31650 {
class NiBlendBoolInterpolator;

bool FUN_141c31650(const NiBlendBoolInterpolator*)
{
    return true;
}
}   // namespace f4m_141c31650

// @f4 0x141c31660
namespace f4m_141c31660 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned char u48;
};

extern unsigned char DAT_142e1f308;
extern void* DAT_142e1f968[];
void FUN_141c2aaa0();

Object* FUN_141c31660(Object* apThis)
{
	FUN_141c2aaa0();
	apThis->pVtable = DAT_142e1f968;
	apThis->u48 = (unsigned char)DAT_142e1f308;
	return apThis;
}
}   // namespace f4m_141c31660

// @f4 0x141c316a0
namespace f4m_141c316a0 {
// FUN_141c316a0: calls virtual function 46 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c316a0 {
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
    virtual void Unk2E();  // 170
};

struct Object_141c316a0 {
    uint64_t unk00;  // 00

    void FUN_141c316a0(Inner_141c316a0* a_object);
};

void Object_141c316a0::FUN_141c316a0(Inner_141c316a0* a_object)
{
    a_object->Unk2E();
}
}   // namespace f4m_141c316a0

// @f4 0x141c318b0
namespace f4m_141c318b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c314a0();

void FUN_141c318b0(void)
{
    FUN_141c314a0();
    return;
}
}   // namespace f4m_141c318b0

// @f4 0x141c318d0
namespace f4m_141c318d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c2a070(void*, int);

void* FUN_141c318d0(void* apArg1, int apArg2)
{
    FUN_141c2a070(apArg1, apArg2);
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
}   // namespace f4m_141c318d0

// @f4 0x141c31930
namespace f4m_141c31930 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b8d0;

class NiBlendBoolInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendBoolInterpolator::GetRTTI() const
{
    return &DAT_145c0b8d0;
}
}   // namespace f4m_141c31930

// @f4 0x141c31940
namespace f4m_141c31940 {
void FUN_141c2bd50();

void FUN_141c31940(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c31940

// @f4 0x141c31950
namespace f4m_141c31950 {
void FUN_141c2bd80();

void FUN_141c31950(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c31950

// @f4 0x141c31960
namespace f4m_141c31960 {
void FUN_141c2bd70();

void FUN_141c31960(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c31960

// @f4 0x141c31970
namespace f4m_141c31970 {
void FUN_141c2bd90();

void FUN_141c31970(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c31970

// @f4 0x141c31980
namespace f4m_141c31980 {
void FUN_141c2bd60();

void FUN_141c31980(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c31980

// @f4 0x141c31ab0
namespace f4m_141c31ab0 {
class NiCloningProcess;

// src: reasoned - Gamebryo-style CopyMembers: base members first, then this class's five fields.
class ClonedObject
{
public:
	void FUN_141c298c0(ClonedObject* a_dest, NiCloningProcess& a_cloning);  // base CopyMembers
	void FUN_141c31ab0(ClonedObject* a_dest, NiCloningProcess& a_cloning);

	uint8_t  unk00[0x48];
	float    value48;  // 48
	float    value4C;  // 4C
	float    value50;  // 50
	float    value54;  // 54
	bool     flag58;   // 58
};

void ClonedObject::FUN_141c31ab0(ClonedObject* a_dest, NiCloningProcess& a_cloning)
{
	FUN_141c298c0(a_dest, a_cloning);
	a_dest->value48 = value48;
	a_dest->value4C = value4C;
	a_dest->value50 = value50;
	a_dest->value54 = value54;
	a_dest->flag58 = flag58;
}
}   // namespace f4m_141c31ab0

// @f4 0x141c31b80
namespace f4m_141c31b80 {
// src: PC_PDB_2019 0x141c31b80
class NiStream;

class NiBlendInterpolator
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

class NiBlendColorInterpolator : public NiBlendInterpolator
{
public:
    virtual bool RegisterStreamables(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c31b80
extern "C" bool FUN_141c29d10(NiBlendInterpolator* interpolator, NiStream& kStream);

// src: PC_PDB_2019 0x141c31b80
bool NiBlendColorInterpolator::RegisterStreamables(NiStream& kStream)
{
    return FUN_141c29d10(this, kStream);
}
}   // namespace f4m_141c31b80

// @f4 0x141c31b90
namespace f4m_141c31b90 {
void FUN_141c29d20();

void FUN_141c31b90(void)
{
    FUN_141c29d20();
    return;
}
}   // namespace f4m_141c31b90

// @f4 0x141c31ba0
namespace f4m_141c31ba0 {
// Writes a blend color interpolator: its base class's data, then its color value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiStream;

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void FUN_141ba9c70(NiStream& stream);   // writes the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator
{
public:
    void FUN_141c29da0(NiStream& stream);   // NiBlendInterpolator::SaveBinary, the base class's own

    unsigned char unknown000[0x48];
};

// src: RTTI (NiBlendColorInterpolator); the value field as the NIF format names it (NifTools nif.xml).
class NiBlendColorInterpolator : public NiBlendInterpolator
{
public:
    void FUN_141c31ba0(NiStream& stream);

    NiColorA value;
};

void NiBlendColorInterpolator::FUN_141c31ba0(NiStream& stream)
{
    NiBlendInterpolator::FUN_141c29da0(stream);
    value.FUN_141ba9c70(stream);
}
}   // namespace f4m_141c31ba0

// @f4 0x141c31d30
namespace f4m_141c31d30 {
extern "C" void FUN_141c2a960(void* self);
extern "C" void* DAT_142e1fb78;
extern "C" uint32_t DAT_14384aa70;
extern "C" uint32_t DAT_14384aa74;
extern "C" uint32_t DAT_14384aa78;
extern "C" uint32_t DAT_14384aa7c;

struct NiBlendColorInterpolator_141c31d30 {
    void* vtable;
    uint8_t unk08[0x40];
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint8_t unk58;
};

extern "C" NiBlendColorInterpolator_141c31d30* FUN_141c31d30(NiBlendColorInterpolator_141c31d30* self)
{
    FUN_141c2a960(self);
    self->vtable = &DAT_142e1fb78;
    self->unk48 = DAT_14384aa70;
    self->unk4c = DAT_14384aa74;
    self->unk50 = DAT_14384aa78;
    self->unk54 = DAT_14384aa7c;
    self->unk58 = 0;
    return self;
}
}   // namespace f4m_141c31d30

// @f4 0x141c31d80
namespace f4m_141c31d80 {
class NiObjectNET;
struct NiColorA;

// src: RTTI (.?AVNiBlendColorInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendColorInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool FUN_141c31e80(NiBlendColorInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiColorA& value);  // StoreSingleValue
void FUN_141c2a4c0(NiBlendColorInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool FUN_141c31f30(NiBlendColorInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiColorA& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 41, overridden by NiBlendColorInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendColorInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiColorA& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = FUN_141c31e80(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        FUN_141c2a4c0(interpolator);
        result = FUN_141c31f30(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace f4m_141c31d80

// @f4 0x141c31e00
namespace f4m_141c31e00 {
class NiBlendColorInterpolator;

bool FUN_141c31e00(const NiBlendColorInterpolator*)
{
    return true;
}
}   // namespace f4m_141c31e00

// @f4 0x141c31e10
namespace f4m_141c31e10 {
extern "C" void FUN_141c2aaa0(void* self);
extern "C" void* DAT_142e1fb78;
extern "C" uint32_t DAT_14384aa70;
extern "C" uint32_t DAT_14384aa74;
extern "C" uint32_t DAT_14384aa78;
extern "C" uint32_t DAT_14384aa7c;

struct NiBlendColorInterpolator_141c31d30 {
    void* vtable;
    uint8_t unk08[0x40];
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint8_t unk58;
};

extern "C" NiBlendColorInterpolator_141c31d30* FUN_141c31e10(NiBlendColorInterpolator_141c31d30* self)
{
    FUN_141c2aaa0(self);
    self->vtable = &DAT_142e1fb78;
    self->unk48 = DAT_14384aa70;
    self->unk4c = DAT_14384aa74;
    self->unk50 = DAT_14384aa78;
    self->unk54 = DAT_14384aa7c;
    self->unk58 = 0;
    return self;
}
}   // namespace f4m_141c31e10

// @f4 0x141c31e60
namespace f4m_141c31e60 {
// FUN_141c31e60: calls virtual function 50 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c31e60 {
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
    virtual void Unk32();  // 190
};

struct Object_141c31e60 {
    uint64_t unk00;  // 00

    void FUN_141c31e60(Inner_141c31e60* a_object);
};

void Object_141c31e60::FUN_141c31e60(Inner_141c31e60* a_object)
{
    a_object->Unk32();
}
}   // namespace f4m_141c31e60
