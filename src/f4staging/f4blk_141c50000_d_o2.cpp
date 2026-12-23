// src/f4staging/f4blk_141c50000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <float.h>
#include <string.h>

// @f4 0x141c5d0f0
namespace f4m_141c5d0f0 {
// NiPSysEmitterCtlr::LoadBinary (vtable slot 27): loads the base modifier-controller data, then reads
// the link id of the visibility interpolator.

struct NiPSysEmitterCtlr;
struct NiStream;

void FUN_141c64820(NiPSysEmitterCtlr* self, NiStream* stream);
void FUN_141bb9fe0(NiStream* stream);

void FUN_141c5d0f0(NiPSysEmitterCtlr* self, NiStream* stream)
{
	FUN_141c64820(self, stream);
	FUN_141bb9fe0(stream);
}
}   // namespace f4m_141c5d0f0

// @f4 0x141c5d300
namespace f4m_141c5d300 {
struct Object;
class Type1_60;

struct Object
{
	char pad00[0x60];
	Type1_60* p60;
};

class Type1_60
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29(unsigned __int64);
};

unsigned char FUN_141c64880();

unsigned char FUN_141c5d300(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned char r0 = FUN_141c64880();
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	Type1_60* v0 = apThis->p60;
	if (v0)
	{
	v0->V29(auiArg1);
	}
	return 1;
}
}   // namespace f4m_141c5d300

// @f4 0x141c5d350
namespace f4m_141c5d350 {
// Writes a particle emitter controller: its base class's data, then a link to its visibility interpolator.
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

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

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

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiPSysModifierCtlr)
class NiPSysModifierCtlr : public NiObject
{
public:
    void FUN_141c64890(NiStream& stream);   // NiPSysModifierCtlr::SaveBinary, the base class's own
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
};

// src: RTTI (NiPSysEmitterCtlr); the field as the NIF format names it (NifTools nif.xml).
class NiPSysEmitterCtlr : public NiPSysModifierCtlr
{
public:
    void FUN_141c5d350(NiStream& stream);

    unsigned char unknown010[0x50];
    NiInterpolator* visibilityInterpolator;
};

void NiPSysEmitterCtlr::FUN_141c5d350(NiStream& stream)
{
    NiPSysModifierCtlr::FUN_141c64890(stream);
    stream.SaveLinkID(visibilityInterpolator);
}
}   // namespace f4m_141c5d350

// @f4 0x141c5d390
namespace f4m_141c5d390 {
// NiPSysEmitterCtlr::IsEqual (vtable slot 31): equal when the base
// modifier-controller data matches and both visibility interpolators are
// equal (or both missing).
struct NiObject
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v30();
	virtual bool IsEqual(NiObject* other);  // slot 31
};
struct NiPSysEmitterCtlr
{
	char pad00[0x60];
	NiObject* visibilityInterp;  // +0x60
};

bool FUN_141c648d0(NiPSysEmitterCtlr* self, NiPSysEmitterCtlr* other);

bool FUN_141c5d390(NiPSysEmitterCtlr* self, NiPSysEmitterCtlr* other)
{
	if (!FUN_141c648d0(self, other))
		return false;
	if (!other->visibilityInterp && self->visibilityInterp || other->visibilityInterp && !self->visibilityInterp)
		return false;
	if (other->visibilityInterp && !other->visibilityInterp->IsEqual(self->visibilityInterp))
		return false;
	return true;
}
}   // namespace f4m_141c5d390

// @f4 0x141c5d400
namespace f4m_141c5d400 {
// The calling thread's current allocation context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* initState) throw();
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class NiPSysModifierCtlr;
void FUN_141c64c10(NiPSysModifierCtlr* controller) throw();

// The controller base.  src: Gamebryo naming
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) NiPSysModifierCtlr {
public:
    NiPSysModifierCtlr() throw() { FUN_141c64c10(this); }
    virtual ~NiPSysModifierCtlr() throw();

    void* operator new(size_t size) throw() { return FUN_141b0efd0(GetMemoryManager(), size, 0, false); }

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// Counted pointer that starts out null.  src: Gamebryo naming
template <class T>
class NiPointer {
public:
    NiPointer() throw() : object(0) {}

    T* object;
};

class NiInterpolator;

// Controls when a particle emitter is active.  src: RTTI; member roles from Gamebryo naming
class NiPSysEmitterCtlr : public NiPSysModifierCtlr {
public:
    NiPSysEmitterCtlr() throw()
        : lastBirthInterpolator(0), unk74(0), lastActive(false)
    {
        lastScaledTime = -FLT_MAX;
    }
    virtual ~NiPSysEmitterCtlr() throw();

    static NiPSysEmitterCtlr* FUN_141c5d400();

    NiPointer<NiInterpolator> activeInterpolator;
    void* lastBirthInterpolator;
    float lastScaledTime;
    uint32_t unk74;
    bool lastActive;
};

// Switches the thread's allocation context for as long as it lives.
struct AllocationContextScope {
    AllocationContextScope(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AllocationContextScope() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// Creates a controller, with the thread's allocation context switched to 0x3E while it is allocated.
NiPSysEmitterCtlr* NiPSysEmitterCtlr::FUN_141c5d400()
{
    AllocationContextScope scope(0x3E);
    return new NiPSysEmitterCtlr;
}
}   // namespace f4m_141c5d400

// @f4 0x141c5d520
namespace f4m_141c5d520 {
// Stops the emitter controller: clears the value at +0x74, makes the time at +0x70 invalid, then stops it as any time controller.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    void FUN_141ba69c0();   // NiTimeController::Stop (src: CommonLibF4 NiTimeController.h)
};

// src: RTTI (NiPSysEmitterCtlr; bases NiPSysModifierCtlr, NiSingleInterpController, NiInterpController)
class NiPSysEmitterCtlr : public NiTimeController
{
public:
    void FUN_141c5d520();

    unsigned char unknown010[0x60];
    float unknown070;      // 070
    uint32_t unknown074;   // 074
};

void NiPSysEmitterCtlr::FUN_141c5d520()
{
    unknown074 = 0;
    unknown070 = -FLT_MAX;
    NiTimeController::FUN_141ba69c0();
}
}   // namespace f4m_141c5d520

// @f4 0x141c5deb0
namespace f4m_141c5deb0 {
struct Object;
class Type1_60;

struct Object
{
	char pad00[0x60];
	Type1_60* p60;
};

class Type1_60
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53(float, float);
};

void FUN_141c1fab0();

void FUN_141c5deb0(Object* apThis, float afArg1, float afArg2)
{
	FUN_141c1fab0();
	Type1_60* v0 = apThis->p60;
	if (v0)
	{
	v0->V53(afArg1, afArg2);
	}
}
}   // namespace f4m_141c5deb0

// @f4 0x141c5df00
namespace f4m_141c5df00 {
class NiInterpolator
{
public:
    void GetActiveTimeRange(float& fBegin, float& fEnd, bool bFlag) const;
};

class NiPSysModifierCtlr_Base
{
public:
    virtual void vf00();
    char data08[0x8];
    uint16_t m_uFlags;       // 0x10
    char data12[0xa];
    enum { MANAGERCONTROLLED_MASK = 0x0020 };
    bool GetBit(uint16_t uMask) const { return (m_uFlags & uMask) != 0; }
    float m_fLoKeyTime;        // 0x1c
    float m_fHiKeyTime;        // 0x20
    char data24[0x24];
    NiInterpolator* m_spInterpolator;  // 0x48
    char data50[0x10];
};

// src: RTTI
class NiPSysEmitterCtlr : public NiPSysModifierCtlr_Base
{
public:
    virtual void ResetTimeExtrema();

    NiInterpolator* m_spEmitterActiveInterpolator;  // 0x60
};

// src: PC_PDB_2019 0x141c5df00
void NiPSysEmitterCtlr::ResetTimeExtrema()
{
    if (!GetBit(MANAGERCONTROLLED_MASK)) {
        m_spInterpolator->GetActiveTimeRange(m_fLoKeyTime, m_fHiKeyTime, true);
        float fLoKeyTime, fHiKeyTime;
        m_spEmitterActiveInterpolator->GetActiveTimeRange(fLoKeyTime, fHiKeyTime, true);
        if (!(fLoKeyTime >= m_fLoKeyTime))
            m_fLoKeyTime = fLoKeyTime;
        if (fHiKeyTime > m_fHiKeyTime)
            m_fHiKeyTime = fHiKeyTime;
    }
}
}   // namespace f4m_141c5df00

// @f4 0x141c5df80
namespace f4m_141c5df80 {
class NiPSysEmitterCtlr;

unsigned int FUN_141c5df80(const NiPSysEmitterCtlr*)
{
    return 0x2u;
}
}   // namespace f4m_141c5df80

// @f4 0x141c5df90
namespace f4m_141c5df90 {
// Names the interpolators of a particle emitter controller by index: 0 the birth rate, 1 the emitter's active
// flag; any other index has none.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// The controller's interpolator names (placeholders until the symbol map names them).
extern const char* DAT_14384bbb8;   // the birth rate interpolator's name
extern const char* DAT_14384bbc0;   // the emitter-active interpolator's name

// Private stand-in until include/ has the type.
// src: RTTI (NiPSysEmitterCtlr)
class NiPSysEmitterCtlr
{
public:
    virtual ~NiPSysEmitterCtlr();
    const char* FUN_141c5df90(uint16_t index);
};

const char* NiPSysEmitterCtlr::FUN_141c5df90(uint16_t index)
{
    if (index == 0)
        return DAT_14384bbb8;
    if (index == 1)
        return DAT_14384bbc0;
    return NULL;
}
}   // namespace f4m_141c5df90

// @f4 0x141c5dfc0
namespace f4m_141c5dfc0 {
struct NameResolver;

extern const char* DAT_14384bbb8;
extern const char* DAT_14384bbc0;
extern const uint16_t DAT_142e1cc04;

uint16_t FUN_141c5dfc0(NameResolver* resolver, const char* name)
{
    const int comparison = _stricmp(name, DAT_14384bbb8);
    if (comparison == 0)
        return static_cast<uint16_t>(comparison);
    if (_stricmp(name, DAT_14384bbc0) == 0)
        return 1;
    return DAT_142e1cc04;
}
}   // namespace f4m_141c5dfc0
