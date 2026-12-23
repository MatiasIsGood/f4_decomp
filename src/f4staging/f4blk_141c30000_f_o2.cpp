// src/f4staging/f4blk_141c30000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x141c3f030
namespace f4m_141c3f030 {
class NiLookAtInterpolator;

bool FUN_141c3f030(const NiLookAtInterpolator*)
{
    return true;
}
}   // namespace f4m_141c3f030

// @f4 0x141c3f040
namespace f4m_141c3f040 {
// Collapses each of the three child interpolators that exists, in turn.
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
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();   // collapses the interpolator
};

// src: RTTI (NiLookAtInterpolator); the three child interpolators named in our own words.
class NiLookAtInterpolator : public NiInterpolator
{
public:
    void FUN_141c3f040();

    unsigned char unknown010[0x40];
    NiInterpolator* interpolators[3];
};

void NiLookAtInterpolator::FUN_141c3f040()
{
    for (int i = 0; i < 3; ++i)
    {
        if (interpolators[i])
            interpolators[i]->unknown1A0();
    }
}
}   // namespace f4m_141c3f040

// @f4 0x141c3f080
namespace f4m_141c3f080 {
// NiLookAtInterpolator::ProcessClone (vtable slot 32): the clone takes the
// cloned field object (no null test here), else keeps the original one.

struct NiObject;

void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
void FUN_141b94ce0(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiLookAtInterpolator {
    char pad00[0x20];
    NiObject* lookAt;   // +0x20
};

void FUN_141c3f080(NiLookAtInterpolator* self, NiCloningProcess* cloning)
{
    FUN_141b94ce0((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiLookAtInterpolator* dest = (NiLookAtInterpolator*)clone;
    NiObject* lookAtClone;
    bool cloned = cloning->cloneMap.Lookup(self->lookAt, lookAtClone);
    dest->lookAt = cloned ? lookAtClone : self->lookAt;
}
}   // namespace f4m_141c3f080

// @f4 0x141c3f190
namespace f4m_141c3f190 {
class Stream_141c3f190 {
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
    virtual void* Slot40(void* name);
};

struct Controller_141c3f190 {
    char unk00[0x20];
    void* target;    // 20
    char name[8];    // 28
};

// src: reasoned; resolves the target by name (slot 40 of the argument) once; false when it cannot. Name unknown.
bool FUN_141c3f190(Controller_141c3f190* controller, Stream_141c3f190* stream)
{
    if (controller->target) {
        return true;
    }
    void* target = stream->Slot40(controller->name);
    if (target) {
        controller->target = target;
        return true;
    }
    return false;
}
}   // namespace f4m_141c3f190

// @f4 0x141c3f270
namespace f4m_141c3f270 {
// Makes the look-at interpolator's three child interpolators cover a time range, each that exists.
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
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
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
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();

    uint32_t refCount;   // 008
};

// src: RTTI (NiInterpolator); slots after NiObject's by their vtable offset
class NiInterpolator : public NiObject
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8(float start, float end);
};

// src: RTTI (NiLookAtInterpolator); its three child interpolators (nif.xml (NifTools): Interpolator: Translation,
// Roll, Scale) held as one array named in our own words
class NiLookAtInterpolator : public NiInterpolator
{
public:
    void FUN_141c3f270(float start, float end);   // GuaranteeTimeRange

    unsigned char unknown010[0x40];
    NiInterpolator* interpolators[3];   // 050
};

void NiLookAtInterpolator::FUN_141c3f270(float start, float end)
{
    for (int32_t i = 0; i < 3; ++i)
    {
        if (interpolators[i])
            interpolators[i]->unknown1A8(start, end);
    }
}
}   // namespace f4m_141c3f270

// @f4 0x141c3f2d0
namespace f4m_141c3f2d0 {
// Reference: saved FNV nilookatinterpolator.cpp interval-clone method. Target adds null-result guard and retained child replacement; method identity unknown.
struct Interpolator {virtual void slot0();virtual void DeleteThis();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual void slot52();
virtual void slot53();
virtual Interpolator* GetInterval(float,float);long references;};
struct Ptr {Interpolator* data;Ptr& operator=(Interpolator* replacement){Interpolator* old=data;if(old!=replacement){if(replacement)_InterlockedIncrement(&replacement->references);data=replacement;if(old && !_InterlockedDecrement(&old->references))old->DeleteThis();}return *this;}};
struct Object:Interpolator {
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
Ptr children[3];Object* FUN_141c2be80(float,float);Object* FUN_141c3f2d0(float,float);};
Object* Object::FUN_141c3f2d0(float start,float end){Object* result=FUN_141c2be80(start,end);if(result){for(int i=0;i<3;++i)if(children[i].data)result->children[i]=children[i].data->GetInterval(start,end);}return result;}
}   // namespace f4m_141c3f2d0

// @f4 0x141c3f380
namespace f4m_141c3f380 {
class NiLookAtInterpolator;

bool FUN_141c3f380(const NiLookAtInterpolator*)
{
    return true;
}
}   // namespace f4m_141c3f380

// @f4 0x141c3f390
namespace f4m_141c3f390 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void FUN_141b41ed0(void*);

void FUN_141c3f390(Object* apArg1)
{
    FUN_141b41ed0(&apArg1->m28);
}
}   // namespace f4m_141c3f390

// @f4 0x141c3f460
namespace f4m_141c3f460 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c3e4c0();

void FUN_141c3f460(void)
{
    FUN_141c3e4c0();
    return;
}
}   // namespace f4m_141c3f460

// @f4 0x141c3f470
namespace f4m_141c3f470 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_141c3f470(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, static_cast<unsigned __int64>(auiCount) * 2);
}
}   // namespace f4m_141c3f470

// @f4 0x141c3f490
namespace f4m_141c3f490 {
class Stream_141c3f490
{
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual void v03(); virtual void v04(); virtual void v05();
    virtual uint64_t Write(const void* buffer, uint64_t size);    // 0x30
    void FUN_141c3f490(const void* buffer, uint32_t count);
    uint64_t unknown08;     // 0x08
};
void Stream_141c3f490::FUN_141c3f490(const void* buffer, uint32_t count)
{
    unknown08 += Write(buffer, count * 2);
}
}   // namespace f4m_141c3f490

// @f4 0x141c3f4b0
namespace f4m_141c3f4b0 {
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

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void FUN_141c3f4b0(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::FUN_141c3f4b0(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141c3f4b0

// @f4 0x141c3f4e0
namespace f4m_141c3f4e0 {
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

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void FUN_141c3f4e0(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::FUN_141c3f4e0(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141c3f4e0

// @f4 0x141c3f530
namespace f4m_141c3f530 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c3e6a0(void*, int);

void* FUN_141c3f530(void* apArg1, int apArg2)
{
    FUN_141c3e6a0(apArg1, apArg2);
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
}   // namespace f4m_141c3f530

// @f4 0x141c3f600
namespace f4m_141c3f600 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bab0;

class NiLookAtInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLookAtInterpolator::GetRTTI() const
{
    return &DAT_145c0bab0;
}
}   // namespace f4m_141c3f600

// @f4 0x141c3f610
namespace f4m_141c3f610 {
struct GetterSelf141c3f610 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    long long value;
};

// src: reasoned - trivial 8-byte field getter at offset 0x58
long long FUN_141c3f610(GetterSelf141c3f610* self)
{
    return self->value;
}
}   // namespace f4m_141c3f610

// @f4 0x141c3f620
namespace f4m_141c3f620 {
struct GetterSelf141c3f620 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long unk50, unk58;
    void* value; // 0x60
};

// src: reasoned â€” returns the pointer member at +0x60.
void* FUN_141c3f620(GetterSelf141c3f620* self)
{
    return self->value;
}
}   // namespace f4m_141c3f620

// @f4 0x141c3f630
namespace f4m_141c3f630 {
// src: reasoned â€” getter for the 8-byte field at offset 0x50
struct C {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long value;
};

long long FUN_141c3f630(C* self)
{
    return self->value;
}
}   // namespace f4m_141c3f630

// @f4 0x141c3f640
namespace f4m_141c3f640 {
void FUN_141c2bd50();

void FUN_141c3f640(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c3f640

// @f4 0x141c3f650
namespace f4m_141c3f650 {
void FUN_141c2bd80();

void FUN_141c3f650(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c3f650

// @f4 0x141c3f660
namespace f4m_141c3f660 {
void FUN_141c2bd70();

void FUN_141c3f660(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c3f660

// @f4 0x141c3f670
namespace f4m_141c3f670 {
void FUN_141c2bd60();

void FUN_141c3f670(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c3f670

// @f4 0x141c3f680
namespace f4m_141c3f680 {
void FUN_141c2bd40();

void FUN_141c3f680(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c3f680

// @f4 0x141c3f800
namespace f4m_141c3f800 {
void FUN_141b94a50();

void FUN_141c3f800(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141c3f800

// @f4 0x141c3f810
namespace f4m_141c3f810 {
// src: modding community (Gamebryo NiStream: RegisterFixedString is vtable slot 7)
class NiStream {
public:
    virtual ~NiStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void RegisterFixedString(const BSFixedString& string);
};

// src: modding community (Gamebryo NiMorphData::MorphTarget: 32 bytes, its frame name at +0x08)
struct NiMorphTarget {
    void* unk00;
    BSFixedString frameName;  // 08
    void* unk10;
    void* unk18;
};

// src: RTTI (.?AVNiMorphData@@); fields from this function, names from the modding community (Gamebryo)
class NiMorphData {
public:
    virtual ~NiMorphData();

    NiMorphTarget* GetMorph(uint32_t index) { return index < morphCount ? &morphs[index] : 0; }

    void* unk08;
    uint32_t morphCount;    // 10
    uint32_t unk14;
    NiMorphTarget* morphs;  // 18
};

bool FUN_141b94a60(NiMorphData* data, NiStream& stream);  // NiObject::RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by NiMorphData) and RTTI. Registers the
// base object, then every morph target's frame name with the stream.
bool RegisterStreamables(NiMorphData* data, NiStream& stream)
{
    if (!FUN_141b94a60(data, stream)) {
        return false;
    }
    for (uint32_t i = 0; i < data->morphCount; ++i) {
        stream.RegisterFixedString(data->GetMorph(i)->frameName);
    }
    return true;
}
}   // namespace f4m_141c3f810

// @f4 0x141c3f890
namespace f4m_141c3f890 {
// Byte sink the stream writes to: slot 6 writes a block, position at 0x08.
class StreamWriter_141c3f890 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual uint64_t unk30(const void* buffer, uint64_t size);

    uint64_t field08;
};

class Stream_141c3f890 {
public:
    uint64_t unk000[116];
    StreamWriter_141c3f890* writer;     // 0x3a0
};

static inline void WriteBytes_141c3f890(Stream_141c3f890* stream, const void* buffer, uint64_t size)
{
    StreamWriter_141c3f890* w = stream->writer;
    w->field08 += w->unk30(buffer, size);
}

static inline void WriteByte_141c3f890(Stream_141c3f890* stream, uint8_t value)
{
    WriteBytes_141c3f890(stream, &value, 1);
}

struct Target_141c3f890 {
    void* values;
    uint8_t field08[0x18];
};

struct Object_141c3f890 {
    uint8_t field00[0x10];
    uint32_t count;             // 0x10
    uint32_t valueCount;        // 0x14
    Target_141c3f890* targets;  // 0x18
    uint8_t flag;               // 0x20
};

void FUN_141b94a80(Object_141c3f890* self, Stream_141c3f890* stream);
void FUN_141bb9af0(Stream_141c3f890* stream, void* data);

void FUN_141c3f890(Object_141c3f890* self, Stream_141c3f890* stream)
{
    FUN_141b94a80(self, stream);
    WriteBytes_141c3f890(stream, &self->count, 4);
    WriteBytes_141c3f890(stream, &self->valueCount, 4);
    WriteByte_141c3f890(stream, self->flag);
    for (uint32_t i = 0; i < self->count; ++i) {
        Target_141c3f890* target = &self->targets[i];
        uint32_t n = self->valueCount;
        FUN_141bb9af0(stream, target->field08);
        if (n != 0)
            WriteBytes_141c3f890(stream, target->values, n * 12);
    }
}
}   // namespace f4m_141c3f890

// @f4 0x141c3f990
namespace f4m_141c3f990 {
// src: PC_PDB_2019 0x141c3f990
// NiMorphData equality: the object base state, the target count, the vertex
// count per target and the relative-target flag must all match, and every morph
// target must compare equal over its vertex block.


// Base of every game object: a vtable pointer plus the reference counter.
class NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    unsigned int m_uiRefCount;   // 0x08
    unsigned int m_uiUnknown;    // 0x0c
};

class NiMorphData : public NiObject
{
public:
    // One morph target: the per-vertex block it holds, compared vertex by
    // vertex against the matching target of the other object.
    class MorphTarget
    {
    public:
        bool IsEqual(MorphTarget* pkTarget, unsigned int uiNumVerts);

        float* m_pfVertices;    // 0x00
        float* m_pfNormals;     // 0x08
        float* m_pfBinormals;   // 0x10
        float* m_pfTangents;    // 0x18
    };

    virtual bool IsEqual(NiObject* pkObject);

    unsigned int m_uiNumTargets;         // 0x10: number of morph targets
    unsigned int m_uiNumVertsPerTarget;  // 0x14: vertices in each target
    MorphTarget* m_aMorphTargets;        // 0x18: the array of targets
    bool m_bRelativeTargets;             // 0x20: offsets are relative, not absolute
};

bool NiMorphData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiMorphData* pkOther = (NiMorphData*)pkObject;

    // The shape is compared first: the targets are only compared one by one when
    // the two objects hold the same number of targets and vertices and agree on how
    // the offsets are stored.
    if (m_uiNumTargets != pkOther->m_uiNumTargets
        || m_uiNumVertsPerTarget != pkOther->m_uiNumVertsPerTarget
        || m_bRelativeTargets != pkOther->m_bRelativeTargets)
    {
        return false;
    }

    // The counts are taken once, for the bounds of the loop below.
    unsigned int uiNumTargets = m_uiNumTargets;
    unsigned int uiOtherNumTargets = pkOther->m_uiNumTargets;
    unsigned int uiNumVerts = m_uiNumVertsPerTarget;

    // Each side is bounded by its own target count; an index past either end
    // contributes no target rather than a read outside the array.
    for (unsigned int i = 0; i < uiNumTargets; i++)
    {
        MorphTarget* pkThat =
            (i < uiOtherNumTargets) ? &pkOther->m_aMorphTargets[i] : 0;
        MorphTarget* pkThis = (i < uiNumTargets) ? &m_aMorphTargets[i] : 0;
        if (!pkThis->IsEqual(pkThat, uiNumVerts))
            return false;
    }

    return true;
}
}   // namespace f4m_141c3f990

// @f4 0x141c3fa50
namespace f4m_141c3fa50 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext_141c3fa50
{
    explicit ScopedMemoryContext_141c3fa50(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141c3fa50() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiObject_FUN_141b94ee0
{
public:
    NiObject_FUN_141b94ee0() throw();
    virtual void Slot0();
    long references;
    char unknown0c[4];
};

class MorphTarget;

class NiObject : public NiObject_FUN_141b94ee0 {};

class NiMorphData : public NiObject
{
public:
    NiMorphData() throw() : m_uiNumTargets(0), m_uiNumVertsPerTarget(0), m_aMorphTargets(0), m_bRelativeTargets(false) {}
    virtual void Slot0();

    static NiObject* CreateObject();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    uint32_t m_uiNumTargets;            // 0x10
    uint32_t m_uiNumVertsPerTarget;     // 0x14
    MorphTarget* m_aMorphTargets;       // 0x18
    bool m_bRelativeTargets;            // 0x20
};

// src: PC_PDB_2019 0x141c3fa50
NiObject* NiMorphData::CreateObject()
{
    ScopedMemoryContext_141c3fa50 context(0x74);
    return new NiMorphData;
}
}   // namespace f4m_141c3fa50

// @f4 0x141c3fb10
namespace f4m_141c3fb10 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned char u20;
};
extern void* DAT_142e22fa8[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_141c3fb10(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e22fa8;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_141c3fb10

// @f4 0x141c3fb50
namespace f4m_141c3fb50 {
extern "C" void* DAT_142e22fa8;
extern "C" void* DAT_142c4cc38;
extern "C" void FUN_141c40070(void* ptr, int mode);
extern "C" volatile long DAT_145c08e70;

struct NiMorphData_141c3fb50 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void FUN_141c3fb50(NiMorphData_141c3fb50* self)
{
    self->vtable = &DAT_142e22fa8;
    void* p = self->unk18;
    if (p != nullptr) {
        FUN_141c40070(p, 3);
    }
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_141c3fb50

// @f4 0x141c3fba0
namespace f4m_141c3fba0 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8 k8;
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};
void FUN_141b41ca0(void* apThis);

Object* FUN_141c3fba0(Object* apThis)
{
	apThis->u0 = 0;
	FUN_141b41ca0(&apThis->k8);
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141c3fba0

// @f4 0x141c3fbe0
namespace f4m_141c3fbe0 {
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned DAT_1438cce00;

extern "C" long _InterlockedDecrement(volatile long* value);

extern "C" void FUN_141b0f450(void* buffer, void* fence);
extern "C" void FUN_141b0f2e0(void* buffer, void* block, int flags);
extern "C" void FUN_141b41e60(void* name);

struct NiInterpolator {
    virtual void dtr_NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount; // 0x08
};

struct MorphTarget {
    void* m_aTargetVerts;                  // 0x00
    char m_kName[8];                       // 0x08 BSFixedString
    float m_fLegacyWeight;                 // 0x10
    char m_pad14[4];                       // 0x14
    NiInterpolator* m_spLegacyInterpolator; // 0x18
};

void FUN_141c3fbe0(MorphTarget* self) // src: PDB 1.10.155 NiMorphData::MorphTarget::~MorphTarget
{
    void* targetVerts = self->m_aTargetVerts;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, targetVerts, 0);

    NiInterpolator* interpolator = self->m_spLegacyInterpolator;
    if (interpolator != nullptr) {
        const unsigned int newRefCount = _InterlockedDecrement(&interpolator->m_uiRefCount);
        if (newRefCount == 0)
            interpolator->DeleteThis();
    }

    FUN_141b41e60(&self->m_kName);
}
}   // namespace f4m_141c3fbe0

// @f4 0x141c3fc50
namespace f4m_141c3fc50 {
// The engine's allocator state and its manager singleton state.  src: reasoned name
extern "C" uint8_t DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

// Prepares the allocator for the current thread.  src: reasoned name
extern "C" void FUN_141b0f450(void* manager, void* state);
// Returns the old pointer to the allocator.  src: reasoned name
extern "C" void FUN_141b0f2e0(void* manager, void* pointer, bool noFree);

// Replaces the pointer held in the slot, releasing the previous one.
// src: reasoned name
void AssignPointer(void** slot, void* value)
{
    void* old = *slot;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(DAT_1438cc980, old, false);

    *slot = value;
}
}   // namespace f4m_141c3fc50

// @f4 0x141c3fcd0
namespace f4m_141c3fcd0 {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// Three floats, allocated from the game heap.
struct FUN_141c3fcd0_Point
{
    float x, y, z;
    static void* operator new[](size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
};

// The raw stream under a load stream: its read function and running position.
class FUN_141c3fcd0_RawStream
{
public:
    virtual void     Unk00();
    virtual void     Unk01();
    virtual void     Unk02();
    virtual void     Unk03();
    virtual void     Unk04();
    virtual uint64_t Read(void* buffer, uint64_t size); // 0x28

    uint64_t position; // 0x08
};

struct FUN_141c3fcd0_Stream
{
    void FUN_141bb9a50(void* value); // reads one value

    uint8_t                  unk000[0x398];
    FUN_141c3fcd0_RawStream* raw; // 0x398

    void ReadBytes(void* buffer, uint64_t size)
    {
        FUN_141c3fcd0_RawStream* r = raw;
        r->position += r->Read(buffer, size);
    }
};

// Reasoned: a block of points loaded from a stream, with one header value read first.
struct FUN_141c3fcd0_Points
{
    FUN_141c3fcd0_Point* points; // 0x00
    uint8_t              header[8]; // 0x08

    void FUN_141c3fcd0(FUN_141c3fcd0_Stream* stream, uint32_t count);
};

void FUN_141c3fcd0_Points::FUN_141c3fcd0(FUN_141c3fcd0_Stream* stream, uint32_t count)
{
    stream->FUN_141bb9a50(header);
    points = new FUN_141c3fcd0_Point[count];
    stream->ReadBytes(points, (count * 3) * sizeof(float));
}
}   // namespace f4m_141c3fcd0

// @f4 0x141c3fd80
namespace f4m_141c3fd80 {
// Binary input stream; Read returns the number of bytes read.
class InputStream_141c3fd80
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

struct LoadStream_141c3fd80
{
    char pad000[0x3A0];
    InputStream_141c3fd80* input;                     // 0x3A0

    void ReadArray(void* buffer, uint32_t size)
    {
        InputStream_141c3fd80* stream = input;
        stream->position += stream->Read(buffer, size);
    }
};

void FUN_141bb9af0(LoadStream_141c3fd80* stream, void* value);

struct PointBlock_141c3fd80
{
    void FUN_141c3fd80(LoadStream_141c3fd80* stream, uint32_t count);

    NiPoint3* points;       // 0x00
    char value08[0x8];      // 0x08
};

// Loads the 0x08 value, then count points into the buffer.
void PointBlock_141c3fd80::FUN_141c3fd80(LoadStream_141c3fd80* stream, uint32_t count)
{
    FUN_141bb9af0(stream, value08);
    if (count)
        stream->ReadArray(points, count * sizeof(NiPoint3));
}
}   // namespace f4m_141c3fd80

// @f4 0x141c3fec0
namespace f4m_141c3fec0 {
extern "C" void FUN_141c40070(void* self, int mode);

struct Cls_141c3fec0 {
    uint8_t unk00[0x10];
    uint32_t field10;
    uint32_t field14;
    void* field18;
};

extern "C" void FUN_141c3fec0(Cls_141c3fec0* self, void* ptr, uint32_t a, uint32_t b)
{
    void* old = self->field18;
    if (old != nullptr) {
        FUN_141c40070(old, 3);
    }
    self->field18 = ptr;
    self->field10 = a;
    self->field14 = b;
}
}   // namespace f4m_141c3fec0
