// src/f4staging/f4blk_141bd0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x141bd0040
namespace f4m_141bd0040 {
extern "C" int FUN_142936d3e(const void* lhs, const void* rhs, size_t count);

struct FUN_141bd0040_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    const void* data;
    uint32_t size;
};

extern "C" bool FUN_141bd0040(FUN_141bd0040_Struct* self, FUN_141bd0040_Struct* other)
{
    if (other == nullptr) {
        return false;
    }
    uint32_t size = self->size;
    if (size != other->size) {
        return false;
    }
    return FUN_142936d3e(self->data, other->data, size) == 0;
}
}   // namespace f4m_141bd0040

// @f4 0x141bd0150
namespace f4m_141bd0150 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned int u20;
};
extern void* DAT_142e19808[];
void FUN_141b965e0(Object* apThis);

Object* FUN_141bd0150(Object* apThis)
{
	FUN_141b965e0(apThis);
	apThis->pVtable = DAT_142e19808;
	apThis->u20 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141bd0150

// @f4 0x141bd0180
namespace f4m_141bd0180 {
extern "C" void* DAT_142e19808;
extern "C" void FUN_141b3d920(void* ptr);
extern "C" void FUN_141b96670(void* self);

struct NiBinaryExtraData_141bd0180 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void FUN_141bd0180(NiBinaryExtraData_141bd0180* self)
{
    self->vtable = &DAT_142e19808;
    FUN_141b3d920(self->unk18);
    self->unk18 = nullptr;
    FUN_141b96670(self);
}
}   // namespace f4m_141bd0180

// @f4 0x141bd01c0
namespace f4m_141bd01c0 {
extern "C" void* DAT_142e19808;
extern "C" void FUN_141b3d920(void* self);
extern "C" void FUN_141b96670(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct NiBinaryExtraData_141bd01c0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* ptr18;
};

extern "C" NiBinaryExtraData_141bd01c0* FUN_141bd01c0(NiBinaryExtraData_141bd01c0* self, uint32_t flags)
{
    self->vtable = &DAT_142e19808;
    FUN_141b3d920(self->ptr18);
    self->ptr18 = nullptr;
    FUN_141b96670(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141bd01c0

// @f4 0x141bd0240
namespace f4m_141bd0240 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a488;

class NiBinaryExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBinaryExtraData::GetRTTI() const
{
    return &DAT_145c0a488;
}
}   // namespace f4m_141bd0240

// @f4 0x141bd0330
namespace f4m_141bd0330 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned char u18;
};

struct Arg1
{
	char pad00[0x18];
	unsigned char u18;
};

void FUN_141b963c0();

void FUN_141bd0330(Object* apThis, Arg1* apArg1)
{
	FUN_141b963c0();
	unsigned char v0 = apThis->u18;
	apArg1->u18 = (unsigned char)v0;
}
}   // namespace f4m_141bd0330

// @f4 0x141bd0360
namespace f4m_141bd0360 {
// Reads boolean extra data: its base data, then its value, stored as one byte.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiExtraData); LoadBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void LoadBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (NiBooleanExtraData); the field as the NIF format names it (NifTools nif.xml).
class NiBooleanExtraData : public NiExtraData
{
public:
    void FUN_141bd0360(NiStream& stream);

    bool booleanData;
};

void NiBooleanExtraData::FUN_141bd0360(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    uint8_t stored;
    stream.istr->Read(&stored, sizeof(stored));
    booleanData = stored != 0;
}
}   // namespace f4m_141bd0360

// @f4 0x141bd03b0
namespace f4m_141bd03b0 {
void FUN_141b96440();

void FUN_141bd03b0(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141bd03b0

// @f4 0x141bd03c0
namespace f4m_141bd03c0 {
void FUN_141b96450();

void FUN_141bd03c0(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141bd03c0

// @f4 0x141bd03d0
namespace f4m_141bd03d0 {
// Writes boolean extra data: its base data, then its value as one byte.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiExtraData); SaveBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void SaveBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (NiBooleanExtraData); the field as the NIF format names it (NifTools nif.xml).
class NiBooleanExtraData : public NiExtraData
{
public:
    void FUN_141bd03d0(NiStream& stream);

    bool booleanData;
};

void NiBooleanExtraData::FUN_141bd03d0(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    uint8_t stored = booleanData;
    stream.ostr->Write(&stored, sizeof(stored));
}
}   // namespace f4m_141bd03d0

// @f4 0x141bd0420
namespace f4m_141bd0420 {
// Whether another object holds the same value (no object: no).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiExtraData); name after CommonLibF4 NiExtraData.h
class NiExtraData : public NiObject
{
public:
    BSFixedString name;   // 010
};

// src: RTTI (NiBooleanExtraData); the field as the NIF format names it (src: nif.xml (NifTools), Boolean Data).
class NiBooleanExtraData : public NiExtraData
{
public:
    bool FUN_141bd0420(NiObject* object);

    bool booleanData;   // 018
};

bool NiBooleanExtraData::FUN_141bd0420(NiObject* object)
{
    if (!object)
        return false;
    if (booleanData != static_cast<NiBooleanExtraData*>(object)->booleanData)
        return false;
    return true;
}
}   // namespace f4m_141bd0420

// @f4 0x141bd0500
namespace f4m_141bd0500 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned char uiValue;
};
extern void* DAT_142e19978[];
void FUN_141b965e0(Object* apThis);

Object* FUN_141bd0500(Object* apThis)
{
	FUN_141b965e0(apThis);
	apThis->pVtable = DAT_142e19978;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_141bd0500

// @f4 0x141bd0540
namespace f4m_141bd0540 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b96670(void* object);

// src: RTTI (NiBooleanExtraData, vtable slot 0 is its scalar deleting destructor)
class NiBooleanExtraData
{
public:
	virtual ~NiBooleanExtraData() { FUN_141b96670(this); }

	void* FUN_141bd0540(unsigned int flags);
};

void* NiBooleanExtraData::FUN_141bd0540(unsigned int flags)
{
	this->NiBooleanExtraData::~NiBooleanExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bd0540

// @f4 0x141bd05a0
namespace f4m_141bd05a0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a498;

class NiBooleanExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBooleanExtraData::GetRTTI() const
{
    return &DAT_145c0a498;
}
}   // namespace f4m_141bd05a0

// @f4 0x141bd05b0
namespace f4m_141bd05b0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern const void* DAT_142e19b08[];

void FUN_141b0f450(void* manager, unsigned* state);
void* FUN_141b0efd0(void* manager, uint64_t size, unsigned alignment, bool inPlace);
void FUN_141b98920(void* node, int value);
void FUN_141baac60(void* plane);
void FUN_1403de4c0(void* array, unsigned size);
void FUN_141b984c0(void* source, void* node, void* cloning);

struct NiPlane_141bd05b0 {
    float x;
    float y;
    float z;
    float w;

    NiPlane_141bd05b0& operator=(const NiPlane_141bd05b0& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }
};

struct NiBSPNode_141bd05b0 {
    const void* vtbl;                     // +0x000
    unsigned char niNodeFields[0x118];    // +0x008
    unsigned char children[0x16];         // +0x120
    uint16_t growBy;                      // +0x136
    unsigned char reserved[8];            // +0x138
    NiPlane_141bd05b0 modelPlane;         // +0x140
    NiPlane_141bd05b0 worldPlane;         // +0x150
};

struct SavedContext {
    uint32_t value;

    void restore() const { DAT_146a8c9c0 = value; }
};

// NiBSPNode::CreateClone  // src: PC_PDB_2019 0x141bd05b0
NiBSPNode_141bd05b0* FUN_141bd05b0(NiBSPNode_141bd05b0* source, void* cloning)
{
    const bool initNeeded = DAT_1438cce00 != 2;
    const SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 59;

    if (initNeeded)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* allocated = FUN_141b0efd0(&DAT_1438cc980, 0x160, 0x10, true);
    NiBSPNode_141bd05b0* clone = (NiBSPNode_141bd05b0*)allocated;
    if (allocated) {
        FUN_141b98920(clone, 0);
        clone->vtbl = DAT_142e19b08;
        FUN_141baac60(&clone->modelPlane);
        FUN_141baac60(&clone->worldPlane);
        FUN_1403de4c0(&clone->children, 2);
        clone->growBy = 0;
    } else {
        clone = 0;
    }

    FUN_141b984c0(source, clone, cloning);
    clone->modelPlane = source->modelPlane;

    saved.restore();
    return clone;
}
}   // namespace f4m_141bd05b0

// @f4 0x141bd06f0
namespace f4m_141bd06f0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};

struct Arg1
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};

void FUN_141b984c0();

void FUN_141bd06f0(Object* apThis, Arg1* apArg1)
{
	FUN_141b984c0();
	apArg1->u140 = apThis->u140;
	apArg1->u144 = apThis->u144;
	apArg1->u148 = apThis->u148;
	unsigned int v0 = apThis->u14c;
	apArg1->u14c = v0;
}
}   // namespace f4m_141bd06f0

// @f4 0x141bd0750
namespace f4m_141bd0750 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x140.  src: reasoned name
struct Owner {
    char unknown000[0x140];
    Member member;

    void FUN_141bd0750(Arg* arg);
};

void FUN_141b98560(Owner* owner, Arg* arg);
void FUN_141baae50(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::FUN_141bd0750(Arg* arg)
{
    FUN_141b98560(this, arg);
    FUN_141baae50(&member, arg);
}
}   // namespace f4m_141bd0750

// @f4 0x141bd0790
namespace f4m_141bd0790 {
void FUN_141b985b0();

void FUN_141bd0790(void)
{
    FUN_141b985b0();
    return;
}
}   // namespace f4m_141bd0790

// @f4 0x141bd07a0
namespace f4m_141bd07a0 {
void FUN_141b98650();

void FUN_141bd07a0(void)
{
    FUN_141b98650();
    return;
}
}   // namespace f4m_141bd07a0

// @f4 0x141bd07b0
namespace f4m_141bd07b0 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x140.  src: reasoned name
struct Owner {
    char unknown000[0x140];
    Member member;

    void FUN_141bd07b0(Arg* arg);
};

void FUN_141b986e0(Owner* owner, Arg* arg);
void FUN_141baaea0(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::FUN_141bd07b0(Arg* arg)
{
    FUN_141b986e0(this, arg);
    FUN_141baaea0(&member, arg);
}
}   // namespace f4m_141bd07b0

// @f4 0x141bd0a80
namespace f4m_141bd0a80 {
void FUN_141ba40f0(void*);
void FUN_141bd0ab0(void*);

void FUN_141bd0a80(void* apArg1)
{
    FUN_141ba40f0(apArg1);
    FUN_141bd0ab0(apArg1);
}
}   // namespace f4m_141bd0a80

// @f4 0x141bd0ab0
namespace f4m_141bd0ab0 {
// Reference: FNV nibspnode.cpp; target uses scalar float precision.
struct Vector {float x,y,z;Vector(){}Vector& operator=(const Vector& v){x=v.x;y=v.y;z=v.z;return *this;}Vector(float a,float b,float c):x(a),y(b),z(c){}float Dot(const Vector& b)const{return x*b.x+y*b.y+z*b.z;}};
struct PlaneValue {Vector normal;float constant;PlaneValue(){}PlaneValue(const Vector& n,float c):normal(n),constant(c){}};
struct Matrix {Vector a;float padA;Vector b;float padB;Vector c;float padC;Vector operator*(const Vector& v)const{return Vector(a.x*v.x+b.x*v.y+c.x*v.z,a.y*v.x+b.y*v.y+c.y*v.z,a.z*v.x+b.z*v.y+c.z*v.z);}};
struct Plane {
unsigned int field0;
unsigned int field4;
unsigned int field8;
unsigned int fieldc;
unsigned int field10;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
unsigned int field30;
unsigned int field34;
unsigned int field38;
unsigned int field3c;
unsigned int field40;
unsigned int field44;
unsigned int field48;
unsigned int field4c;
unsigned int field50;
unsigned int field54;
unsigned int field58;
unsigned int field5c;
unsigned int field60;
unsigned int field64;
unsigned int field68;
unsigned int field6c;
Matrix rotation;Vector translation;float scale;
unsigned int fieldb0;
unsigned int fieldb4;
unsigned int fieldb8;
unsigned int fieldbc;
unsigned int fieldc0;
unsigned int fieldc4;
unsigned int fieldc8;
unsigned int fieldcc;
unsigned int fieldd0;
unsigned int fieldd4;
unsigned int fieldd8;
unsigned int fielddc;
unsigned int fielde0;
unsigned int fielde4;
unsigned int fielde8;
unsigned int fieldec;
unsigned int fieldf0;
unsigned int fieldf4;
unsigned int fieldf8;
unsigned int fieldfc;
unsigned int field100;
unsigned int field104;
unsigned int field108;
unsigned int field10c;
unsigned int field110;
unsigned int field114;
unsigned int field118;
unsigned int field11c;
unsigned int field120;
unsigned int field124;
unsigned int field128;
unsigned int field12c;
unsigned int field130;
unsigned int field134;
unsigned int field138;
unsigned int field13c;
PlaneValue model,world;
 void FUN_141bd0ab0();
};
void Plane::FUN_141bd0ab0(){Vector normal=rotation*model.normal;float constant=translation.Dot(normal);world=PlaneValue(normal,constant+scale*model.constant);}
}   // namespace f4m_141bd0ab0

// @f4 0x141bd0bc0
namespace f4m_141bd0bc0 {
extern "C" void* DAT_142e19b08;
extern "C" void FUN_141b98920(void* self, uint32_t flags);
extern "C" void FUN_141baac60(void* self);
extern "C" void FUN_1403de4c0(void* self, uint32_t value);

struct NiBSPNode_141bd0bc0 {
    void* vtable;
    uint8_t unk08[0x118];
    uint8_t unk120[0x16];
    uint16_t unk136;
    uint8_t unk138[0x08];
    uint8_t unk140[0x10];
    uint8_t unk150[0x08];
};

extern "C" NiBSPNode_141bd0bc0* FUN_141bd0bc0(NiBSPNode_141bd0bc0* self)
{
    FUN_141b98920(self, 0);
    self->vtable = &DAT_142e19b08;
    FUN_141baac60(&self->unk140);
    FUN_141baac60(&self->unk150);
    FUN_1403de4c0(&self->unk120, 2);
    self->unk136 = 0;
    return self;
}
}   // namespace f4m_141bd0bc0

// @f4 0x141bd0ca0
namespace f4m_141bd0ca0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141b989c0(void*, int);

void* FUN_141bd0ca0(void* apArg1, int apArg2)
{
    FUN_141b989c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bd0ca0

// @f4 0x141bd0d00
namespace f4m_141bd0d00 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a4b0;

class NiBSPNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSPNode::GetRTTI() const
{
    return &DAT_145c0a4b0;
}
}   // namespace f4m_141bd0d00

// @f4 0x141bd0d10
namespace f4m_141bd0d10 {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4And8To8_141bd0d10(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}
}   // namespace f4m_141bd0d10

// @f4 0x141bd0e80
namespace f4m_141bd0e80 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

void FUN_141b963c0();

void FUN_141bd0e80(Object* apThis, Arg1* apArg1)
{
	FUN_141b963c0();
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	apArg1->u20 = apThis->u20;
	unsigned int v0 = apThis->u24;
	apArg1->u24 = v0;
}
}   // namespace f4m_141bd0e80

// @f4 0x141bd0ec0
namespace f4m_141bd0ec0 {
extern "C" {
    void FUN_141b96400(void* self, void* stream);
    void FUN_141ba9bc0(void* param1, void* param2);
}

struct NiExtraData {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    void* data_field;
};

void FUN_141bd0ec0(NiExtraData* self, void* stream) {
    FUN_141b96400(self, stream);
    FUN_141ba9bc0((uint8_t*)self + 0x18, stream);
}
}   // namespace f4m_141bd0ec0

// @f4 0x141bd0f00
namespace f4m_141bd0f00 {
void FUN_141b96440();

void FUN_141bd0f00(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141bd0f00

// @f4 0x141bd0f10
namespace f4m_141bd0f10 {
void FUN_141b96450();

void FUN_141bd0f10(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141bd0f10

// @f4 0x141bd0f20
namespace f4m_141bd0f20 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Member member;

    void FUN_141bd0f20(Arg* arg);
};

void FUN_141b964a0(Owner* owner, Arg* arg);
void FUN_141ba9c70(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::FUN_141bd0f20(Arg* arg)
{
    FUN_141b964a0(this, arg);
    FUN_141ba9c70(&member, arg);
}
}   // namespace f4m_141bd0f20
