// src/f4staging/f4blk_141cd0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "NiPoint3.h"

// @f4 0x141cd8040
namespace f4m_141cd8040 {
class BSTriShape
{
public:
    uint64_t unk00[46];
};

class BSMergeInstancedTriShape : public BSTriShape
{
public:
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;

    void* pShapeDataBuffer;
    void* pLookupTableBuffer;
    uint32_t pVertexShaderConstants[8];
    unsigned int NumberOfPrimitivesInLodLevelA[3];
};

// src: PC_PDB_2019 0x141cd8040
unsigned int BSMergeInstancedTriShape::GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const
{
    unsigned int uiTotal = 0;
    if ((auiLODMode & 0x80) > 0)
    {
        uiTotal = NumberOfPrimitivesInLodLevelA[auiLODMode & ~0x80u];
    }
    else
    {
        for (unsigned int i = 0; i < auiLODMode; ++i)
        {
            uiTotal += NumberOfPrimitivesInLodLevelA[i];
        }
    }
    return uiTotal;
}
}   // namespace f4m_141cd8040

// @f4 0x141cd80d0
namespace f4m_141cd80d0 {
struct Settings_141cd80d0 {
    uint8_t unk000[0x180];
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18c;
    uint32_t unk190;
    uint32_t unk194;
    uint64_t unk198;
};

void FUN_141cd80d0(Settings_141cd80d0* self, uint64_t mask, uint32_t value)
{
    uint64_t zero = 0;
    if (mask & 0x200800000000000ULL)
        self->unk180 = (uint32_t)(mask >> 14) & 0x3c;
    else
        self->unk180 = (uint32_t)zero;
    if (mask & 0x401000000000000ULL)
        self->unk184 = (uint32_t)(mask >> 18) & 0x3c;
    else
        self->unk184 = (uint32_t)zero;
    if (mask & 0x80200000000000ULL)
        self->unk188 = (uint32_t)(mask >> 6) & 0x3c;
    else
        self->unk188 = (uint32_t)zero;
    if (mask & 0x802000000000000ULL)
        self->unk18c = (uint32_t)(mask >> 22) & 0x3c;
    else
        self->unk18c = (uint32_t)zero;
    self->unk190 = (uint32_t)(mask << 2) & 0x3c;
    self->unk194 = value;
    self->unk198 = zero;
}
}   // namespace f4m_141cd80d0

// @f4 0x141cd81a0
namespace f4m_141cd81a0 {
uint64_t FUN_141d0e040(uint64_t, uint32_t, uint64_t, uint32_t, uint8_t, uint64_t, uint8_t, uint8_t);

extern unsigned char DAT_1461e0900[];

uint64_t FUN_141cd81a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = FUN_141d0e040(reinterpret_cast<uintptr_t>(DAT_1461e0900), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x50), arg3, 0, 0, arg2, 0, 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x170) = callResult1;
    return callResult1;
}
}   // namespace f4m_141cd81a0

// @f4 0x141cd81f0
namespace f4m_141cd81f0 {
struct Object;

struct Object
{
	char pad00[0x178];
	unsigned __int64 u178;
};

extern char DAT_1461e0900[];
unsigned __int64 FUN_141d0da80(void*, unsigned int, unsigned __int64);

void FUN_141cd81f0(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	unsigned __int64 r0 = FUN_141d0da80(DAT_1461e0900, (unsigned int)auiArg2, auiArg1);
	unsigned __int64 v0 = r0;
	apThis->u178 = v0;
}
}   // namespace f4m_141cd81f0

// @f4 0x141cd8220
namespace f4m_141cd8220 {
extern __declspec(thread) int DAT_146a8c9c0;

struct Settings {
    uint8_t pad0[0x11d];
    uint8_t mode;
    uint8_t value;
};

struct Inner {
    uint8_t pad0[0x48];
    Settings* settings;
};

int FUN_141cd8040(void* data, uint32_t value) throw();
void FUN_141bb11e0(void* data, void* value) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

class Data {
public:
    uint8_t pad0[0x138];
    Inner* inner;
    void FUN_141cd8220(void* arg);
};

void Data::FUN_141cd8220(void* arg)
{
    ContextGuard guard(0x3f);
    Settings* s = inner->settings;
    uint32_t value = s->value;
    bool other = s->mode != 2;
    bool first = FUN_141cd8040(this, value) != 0;
    if (other) {
        other = FUN_141cd8040(this, value | 0x80) != 0;
    }
    if (first || other) {
        FUN_141bb11e0(this, arg);
    }
}
}   // namespace f4m_141cd8220

// @f4 0x141cd82f0
namespace f4m_141cd82f0 {
class BSMergeInstancedTriShape
{
public:
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;
    bool GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade);
};

// src: PC_PDB_2019 0x141cd82f0
bool BSMergeInstancedTriShape::GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade)
{
    bool lodRenderable = GetNumPrimitivesAtLodMode(auiLODMode) != 0;
    bool fadeRenderable = abMeshLODFade;
    if (abMeshLODFade)
        fadeRenderable = GetNumPrimitivesAtLodMode(auiFadeLOD) != 0;
    return lodRenderable || fadeRenderable;
}
}   // namespace f4m_141cd82f0

// @f4 0x141cd8370
namespace f4m_141cd8370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141cd7f40(void*, int);

void* FUN_141cd8370(void* apArg1, int apArg2)
{
    FUN_141cd7f40(apArg1, apArg2);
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
}   // namespace f4m_141cd8370

// @f4 0x141cd83d0
namespace f4m_141cd83d0 {
class NiRTTI;
class BSMergeInstancedTriShape;
extern const NiRTTI DAT_14609a060;

// src: RTTI identifies the receiver of FUN_141cd83d0. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSMergeInstancedTriShape_GetRTTI(const BSMergeInstancedTriShape*)
{
    return &DAT_14609a060;
}
}   // namespace f4m_141cd83d0

// @f4 0x141cd83e0
namespace f4m_141cd83e0 {
void FUN_141cd8040();

void FUN_141cd83e0(void)
{
    FUN_141cd8040();
    return;
}
}   // namespace f4m_141cd83e0

// @f4 0x141cd83f0
namespace f4m_141cd83f0 {
class BSMergeInstancedTriShape;

BSMergeInstancedTriShape* FUN_141cd83f0(BSMergeInstancedTriShape* self)
{
    return self;
}
}   // namespace f4m_141cd83f0

// @f4 0x141cd8400
namespace f4m_141cd8400 {
bool FUN_141cd8400(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x11d) != 0x2u;
}
}   // namespace f4m_141cd8400

// @f4 0x141cd8410
namespace f4m_141cd8410 {
// Reasoned: the flag byte at 0x11e with bit 7 forced on.
struct FUN_141cd8410_Object
{
    uint32_t FUN_141cd8410() const;

    uint8_t unk000[0x11e];
    uint8_t flags; // 0x11e
};

uint32_t FUN_141cd8410_Object::FUN_141cd8410() const
{
    return flags | 0x80;
}
}   // namespace f4m_141cd8410

// @f4 0x141cd8420
namespace f4m_141cd8420 {
// movzx eax, byte ptr [rcx + 0x11e]. // src: reasoned name

unsigned char FUN_141cd8420(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x11e);
}
}   // namespace f4m_141cd8420

// @f4 0x141cd84e0
namespace f4m_141cd84e0 {
uint64_t FUN_141cd4700();
class DispatchInterface141cd84e0_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cd84e0_5a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_141cd84e0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_141cd4700();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x140);
    const uint64_t callResult421 = reinterpret_cast<DispatchInterface141cd84e0_2a*>(value291)->Invoke(arg3);
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arg2 + 0x140);
    if (!(value481 == callResult421)) {
        if (!(callResult421 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult421)->value);
        }
        *reinterpret_cast<uint64_t*>(arg2 + 0x140) = callResult421;
        if (!(value481 == 0)) {
            const uint32_t atomicValue811 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value481)->value));
            if (!(atomicValue811 != 0)) {
                const uint64_t value871 = *reinterpret_cast<const uint64_t*>(value481);
                reinterpret_cast<DispatchInterface141cd84e0_5a*>(value481)->Invoke();
            }
        }
    }
    const uint32_t value931 = *reinterpret_cast<const uint32_t*>(arg1 + 0x148);
    *reinterpret_cast<uint32_t*>(arg2 + 0x148) = value931;
    return value931;
}
}   // namespace f4m_141cd84e0

// @f4 0x141cd8560
namespace f4m_141cd8560 {
uint64_t FUN_141b98560();
uint64_t FUN_141bb9fe0(uint64_t);
class DispatchInterface141cd8560_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141cd8560(uint64_t arg1, uint64_t arg2)
{
    FUN_141b98560();
    const uint64_t callResult2 = FUN_141bb9fe0(arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    if (value3 < 0x4e) {
        return callResult2;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cd8560_3d*>(value4)->Invoke(arg1 + 0x148, 4);
    *reinterpret_cast<uint64_t*>(value4 + 0x8) = (*reinterpret_cast<const uint64_t*>(value4 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141cd8560

// @f4 0x141cd85c0
namespace f4m_141cd85c0 {
uint64_t FUN_141b985b0();
uint64_t FUN_141bba1a0(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cd85c0_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141cd85c0(uint64_t arg1, uint64_t arg2)
{
    FUN_141b985b0();
    const uint64_t callResult241 = FUN_141bba1a0(arg2);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x140);
    if (value291 == callResult241) {
        return callResult241;
    } else {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x140) = callResult241;
        if (value291 == 0) {
            return callResult241;
        } else {
            const uint32_t atomicValue621 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (atomicValue621 != 0) {
                return callResult241;
            } else {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value291);
                const uint64_t callResult711 = reinterpret_cast<DispatchInterface141cd85c0_47*>(value291)->Invoke();
                return callResult711;
            }
        }
    }
}
}   // namespace f4m_141cd85c0

// @f4 0x141cd8620
namespace f4m_141cd8620 {
extern "C" bool FUN_141b98650(void* self, void* arg);

struct Cls_141cd8620 {
    uint8_t unk00[0x140];
    void* ptr140;
};

extern "C" bool FUN_141cd8620(Cls_141cd8620* self, void* arg)
{
    if (!FUN_141b98650(self, arg)) {
        return false;
    }
    void* obj = self->ptr140;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(vtable[0xe8 / 8]);
    fn(obj, arg);
    return true;
}
}   // namespace f4m_141cd8620

// @f4 0x141cd8670
namespace f4m_141cd8670 {
// Writes a multi-bound node: its node data, a link to its multi-bound object, then its culling mode.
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

// src: RTTI (NiNode)
class NiNode : public NiObject
{
public:
    void FUN_141b986e0(NiStream& stream);   // NiNode::SaveBinary, the base class's own
};

// src: RTTI (BSMultiBound)
class BSMultiBound : public NiObject
{
};

// src: RTTI (BSMultiBoundNode); its two fields as the NIF format names them (NifTools nif.xml).
class BSMultiBoundNode : public NiNode
{
public:
    void FUN_141cd8670(NiStream& stream);

    unsigned char unknown010[0x130];
    BSMultiBound* multiBound;
    uint32_t cullingMode;
};

void BSMultiBoundNode::FUN_141cd8670(NiStream& stream)
{
    NiNode::FUN_141b986e0(stream);
    stream.SaveLinkID(multiBound);
    stream.ostr->Write(&cullingMode, sizeof(cullingMode));
}
}   // namespace f4m_141cd8670

// @f4 0x141cd86d0
namespace f4m_141cd86d0 {
// Compares the node with another as any node does, then answers whether both have the same multi-bound (the node comparison's own answer is not used).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class BSMultiBound;

// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiNode; bases NiAVObject, NiObjectNET)
class NiNode : public NiObject
{
public:
    bool FUN_141b98770(NiObject* object);   // NiNode's IsEqual (src: CommonLibF4 NiObject.h, slot 1F)
};

// src: RTTI (BSNiNode)
class BSNiNode : public NiNode
{
};

// src: RTTI (BSMultiBoundNode); the field as the NIF format names it (src: nif.xml (NifTools), Multi Bound).
class BSMultiBoundNode : public BSNiNode
{
public:
    bool FUN_141cd86d0(NiObject* object);   // IsEqual

    unsigned char unknown010[0x130];
    BSMultiBound* multiBound;   // 140
};

bool BSMultiBoundNode::FUN_141cd86d0(NiObject* object)
{
    NiNode::FUN_141b98770(object);
    if (multiBound != static_cast<BSMultiBoundNode*>(object)->multiBound)
        return false;
    return true;
}
}   // namespace f4m_141cd86d0

// @f4 0x141cd8710
namespace f4m_141cd8710 {
// FUN_141cd8710: BSMultiBoundNode creation function: allocates a 16-byte aligned node from the
// small-block pool, builds the NiNode base, installs the vtable and clears the multi-bound
// fields.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void* FUN_141b0efd0(InstancePool* a_pool, unsigned long long a_size, unsigned int a_alignment, bool a_aligned);

class BSMultiBoundNode
{
public:
    virtual ~BSMultiBoundNode() {}

    void FUN_141cd4710();

    unsigned char pad008[0x138];
    void* multiBound;
    unsigned int cullingMode;
    unsigned char pad14c[0x4];
};

BSMultiBoundNode* FUN_141cd8710()
{
    if (DAT_1438cce00.state != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    BSMultiBoundNode* node = static_cast<BSMultiBoundNode*>(FUN_141b0efd0(&DAT_1438cc980, 0x150, 0x10, true));
    if (node) {
        node->FUN_141cd4710();
        node->BSMultiBoundNode::~BSMultiBoundNode();
        node->multiBound = 0;
        *reinterpret_cast<unsigned long long*>(&node->cullingMode) = 0;
        return node;
    }
    return 0;
}
}   // namespace f4m_141cd8710

// @f4 0x141cd8790
namespace f4m_141cd8790 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned __int64 u140;
	unsigned __int64 u148;
};
extern void* DAT_142e31e98[];
void FUN_141cd4710(Object* apThis);

Object* FUN_141cd8790(Object* apThis)
{
	FUN_141cd4710(apThis);
	apThis->pVtable = DAT_142e31e98;
	apThis->u140 = 0;
	apThis->u148 = 0;
	return apThis;
}
}   // namespace f4m_141cd8790

// @f4 0x141cd87d0
namespace f4m_141cd87d0 {
extern "C" void FUN_141cd4740(void* self, void* param, uint8_t flag);
extern "C" void* DAT_142e31e98;

struct BSMultiBoundNode_141cd87d0 {
    void* vtable;
    uint8_t unk08[0x138];
    void* unk140;
    void* unk148;
};

extern "C" BSMultiBoundNode_141cd87d0* FUN_141cd87d0(BSMultiBoundNode_141cd87d0* self, void* param)
{
    FUN_141cd4740(self, param, 1);
    self->vtable = &DAT_142e31e98;
    self->unk140 = nullptr;
    self->unk148 = nullptr;
    return self;
}
}   // namespace f4m_141cd87d0

// @f4 0x141cd8810
namespace f4m_141cd8810 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObject_141cd8810
{
public:
    virtual ~RefObject_141cd8810();
    virtual void DeleteThis();

    uint32_t refCount;      // 0x08
};

class Handle_141cd8810
{
public:
    ~Handle_141cd8810() throw()
    {
        RefObject_141cd8810* p = object;
        if (p && AtomicDecrement((long*)&p->refCount) == 0)
            p->DeleteThis();
    }

    void Reset() throw()
    {
        RefObject_141cd8810* p = object;
        if (p) {
            object = 0;
            if (AtomicDecrement((long*)&p->refCount) == 0)
                p->DeleteThis();
        }
    }

    RefObject_141cd8810* object;
};

class Base_FUN_141cd4a20
{
public:
    virtual void v0();
    virtual ~Base_FUN_141cd4a20() throw();

    char pad08[0x140 - 0x8];
};

class BSMultiBoundNode : public Base_FUN_141cd4a20
{
public:
    virtual ~BSMultiBoundNode() throw();

    Handle_141cd8810 multiBound;    // 0x140
};

BSMultiBoundNode::~BSMultiBoundNode() throw()
{
    multiBound.Reset();
}
}   // namespace f4m_141cd8810

// @f4 0x141cd8880
namespace f4m_141cd8880 {
class BSMultiBoundRoom;

BSMultiBoundRoom* FUN_141cd8880(BSMultiBoundRoom* self)
{
    return self;
}
}   // namespace f4m_141cd8880

// @f4 0x141cd8a20
namespace f4m_141cd8a20 {
// src: PC_PDB_2019 0x141cd8a20

class NiBound
{
public:
    void Set(const NiPoint3& center, float radius)
    {
        m_kCenter = center;
        m_fRadius = radius;
    }
    void Merge(const NiBound*);
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
};
class BSMultiBoundShape
{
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
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual bool GetNiBound(NiBound*);
};
template<class T> class NiPointer
{
public:
    T* ptr;
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
};
class BSMultiBound
{
public:
    unsigned char prefix[0x18];
    NiPointer<BSMultiBoundShape> spShape;
};
class NiAVObject
{
public:
    virtual void UpdateWorldBound();
    unsigned char beforeBound[0xa8];
    NiBound worldBound;
    unsigned char remaining[0x60];
};
template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* data;
    unsigned short capacity, freeIndex, size, growth;
    T& operator[](unsigned int i) const { return data[i]; }
};
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > children;
    unsigned char nodeTail[8];
};
class BSNiNode : public NiNode {};
class BSCullingProcess
{
public:
    enum BSCPCullingType : int;
};
class BSMultiBoundNode : public BSNiNode
{
public:
    virtual void UpdateWorldBound();
    NiPointer<BSMultiBound> spMultiBound;
    BSCullingProcess::BSCPCullingType CullingMode;
    float fLastAccumTime;
};
static_assert(sizeof(BSMultiBoundNode) == 0x150, "BSMultiBoundNode layout");

void BSMultiBoundNode::UpdateWorldBound()
{
    if (spMultiBound && spMultiBound->spShape)
    {
        spMultiBound->spShape->GetNiBound(&worldBound);
        return;
    }

    unsigned int count = children.freeIndex;
    worldBound.m_iRadiusAsInt = 0;
    unsigned int i = 0;
    for (; i < count; ++i)
    {
        NiAVObject* child = children[i];
        if (child && child->worldBound.m_iRadiusAsInt)
        {
            worldBound.Set(child->worldBound.m_kCenter, child->worldBound.m_fRadius);
            ++i;
            break;
        }
    }
    for (; i < count; ++i)
    {
        NiAVObject* child = children[i];
        if (child && child->worldBound.m_iRadiusAsInt)
            worldBound.Merge(&child->worldBound);
    }
}
}   // namespace f4m_141cd8a20

// @f4 0x141cd8d10
namespace f4m_141cd8d10 {
// The upward update pass of a multi-bound node: the node's own pass, then the world bound is updated.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class NiUpdateData;

// Private stand-ins until include/ has the types; slots and names after CommonLibF4 NiAVObject.h and NiNode.h,
// slots no allowed source names by their vtable offset.
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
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
    virtual void UpdateWorldBound();   // src: CommonLibF4 NiAVObject.h, slot 0x33
};

// src: RTTI (NiNode)
class NiNode : public NiAVObject
{
public:
    void FUN_141b99660(NiUpdateData& data);   // NiNode::UpdateUpwardPass (src: CommonLibF4 NiNode.h, slot 0x42)
};

// src: RTTI (BSMultiBoundNode)
class BSMultiBoundNode : public NiNode
{
public:
    void FUN_141cd8d10(NiUpdateData& data);
};

void BSMultiBoundNode::FUN_141cd8d10(NiUpdateData& data)
{
    NiNode::FUN_141b99660(data);
    UpdateWorldBound();
}
}   // namespace f4m_141cd8d10

// @f4 0x141cd8d40
namespace f4m_141cd8d40 {
class BSMultiBoundNode;

int FUN_141cd8d40(const BSMultiBoundNode*)
{
    return 0;
}
}   // namespace f4m_141cd8d40

// @f4 0x141cd8d50
namespace f4m_141cd8d50 {
// src: PC_PDB_2019 0x141cd8d50
class NiRTTI
{
public:
    const char* name;
    const NiRTTI* base;
};
extern "C" const NiRTTI DAT_14609a070;

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
private:
    unsigned char objectState[0x20];
};

class NiNode;
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    unsigned char sceneState[0xf0];
};
class NiNode : public NiAVObject { unsigned char childState[0x20]; };
class BSNiNode : public NiNode {};
class BSMultiBound;
template<class T> class NiPointer { T* ptr; };
class BSCullingProcess { public: enum BSCPCullingType : int; };

class BSMultiBoundNode : public BSNiNode
{
public:
    static BSMultiBoundNode* FindMultiboundNode(NiAVObject* apObject);
    NiPointer<BSMultiBound> spMultiBound;
    BSCullingProcess::BSCPCullingType CullingMode;
    float fLastAccumTime;
};

static_assert(sizeof(NiAVObject) == 0x120, "NiAVObject layout");
static_assert(sizeof(BSMultiBoundNode) == 0x150, "BSMultiBoundNode layout");

inline BSMultiBoundNode* ExactCast(NiAVObject* p)
{
    if (p && p->GetRTTI() == &DAT_14609a070)
        return static_cast<BSMultiBoundNode*>(p);
    return 0;
}

BSMultiBoundNode* BSMultiBoundNode::FindMultiboundNode(NiAVObject* apObject)
{
    if (apObject)
    {
        while (!ExactCast(apObject))
        {
            if (!apObject->m_pkParent)
                return 0;
            apObject = apObject->m_pkParent;
        }
    }
    if (apObject && apObject->GetRTTI() == &DAT_14609a070)
        return static_cast<BSMultiBoundNode*>(apObject);
    return 0;
}
}   // namespace f4m_141cd8d50

// @f4 0x141cd8dc0
namespace f4m_141cd8dc0 {
// A multi-bound scene node.  Only the member forwarded by this virtual is
// modelled.  src: RTTI (BSMultiBoundNode)
struct BSMultiBoundNode {
    uint8_t pad000[0x140];  // 0x000
    void* multiBound;       // 0x140
};

extern "C" bool FUN_141caa930(void* multiBound);

// Forwards the query to the node's multi bound.  src: reasoned name (RTTI:
// BSMultiBoundNode, vtable slot 68)
bool BSMultiBoundNode_Forward(BSMultiBoundNode* self)
{
    return FUN_141caa930(self->multiBound);
}
}   // namespace f4m_141cd8dc0

// @f4 0x141cd8de0
namespace f4m_141cd8de0 {
// Whether the node's multi-bound data passes its check against a bound.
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

class BSMultiBound;

// src: CommonLibF4 NiBound.h
class NiBound;

// The multi-bound's data as the NIF format names its type (src: nif.xml (NifTools), BSMultiBoundData); slots
// after NiObject's by their vtable offset.
class BSMultiBoundData : public NiObject
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual bool unknown150(const BSMultiBound& bound);
    virtual bool unknown158(const NiBound& bound);
};

// src: RTTI (BSMultiBound); the field as the NIF format names it (src: nif.xml (NifTools), Data).
class BSMultiBound : public NiObject
{
public:
    unsigned char unknown010[0x8];
    BSMultiBoundData* data;   // 018
};

// src: RTTI (BSMultiBoundNode); the field as the NIF format names it (src: nif.xml (NifTools), Multi Bound).
class BSMultiBoundNode : public NiObject
{
public:
    bool FUN_141cd8de0(const NiBound& bound);

    unsigned char unknown010[0x130];
    BSMultiBound* multiBound;   // 140
};

bool BSMultiBoundNode::FUN_141cd8de0(const NiBound& bound)
{
    return multiBound->data->unknown158(bound);
}
}   // namespace f4m_141cd8de0

// @f4 0x141cd8e00
namespace f4m_141cd8e00 {
// Whether the node's multi-bound data passes its check against another multi-bound.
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

class BSMultiBound;

// src: CommonLibF4 NiBound.h
class NiBound;

// The multi-bound's data as the NIF format names its type (src: nif.xml (NifTools), BSMultiBoundData); slots
// after NiObject's by their vtable offset.
class BSMultiBoundData : public NiObject
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual bool unknown150(const BSMultiBound& bound);
    virtual bool unknown158(const NiBound& bound);
};

// src: RTTI (BSMultiBound); the field as the NIF format names it (src: nif.xml (NifTools), Data).
class BSMultiBound : public NiObject
{
public:
    unsigned char unknown010[0x8];
    BSMultiBoundData* data;   // 018
};

// src: RTTI (BSMultiBoundNode); the field as the NIF format names it (src: nif.xml (NifTools), Multi Bound).
class BSMultiBoundNode : public NiObject
{
public:
    bool FUN_141cd8e00(const BSMultiBound& bound);

    unsigned char unknown010[0x130];
    BSMultiBound* multiBound;   // 140
};

bool BSMultiBoundNode::FUN_141cd8e00(const BSMultiBound& bound)
{
    return multiBound->data->unknown150(bound);
}
}   // namespace f4m_141cd8e00

// @f4 0x141cd8e20
namespace f4m_141cd8e20 {
void FUN_141cd8710();

void FUN_141cd8e20(void)
{
    FUN_141cd8710();
    return;
}
}   // namespace f4m_141cd8e20

// @f4 0x141cd8e30
namespace f4m_141cd8e30 {
// Writes a 4-byte value from a_data through virtual 0x28 and advances the stream position by the bytes written.

class Stream141cd8e30
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual uint64_t Write(const void* a_data, uint32_t a_size);  // 28

	void FUN_141cd8e30(const void* a_data);

	uint64_t position;  // 08
};

void Stream141cd8e30::FUN_141cd8e30(const void* a_data)
{
	position += Write(a_data, 4);
}
}   // namespace f4m_141cd8e30

// @f4 0x141cd8e50
namespace f4m_141cd8e50 {
struct PositionTrackingStream {
    typedef size_t (*Transfer)(PositionTrackingStream*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(PositionTrackingStream* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141cd8e50

// @f4 0x141cd8e70
namespace f4m_141cd8e70 {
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

    void FUN_141cd8e70(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::FUN_141cd8e70(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace f4m_141cd8e70

// @f4 0x141cd8ea0
namespace f4m_141cd8ea0 {
// src: PDB 1.10.155  NiStreamSaveEnum<enum BSCullingProcess::BSCPCullingType>
// Writes one enum value to the stream's binary output, accounting for the
// number of bytes actually written.

class NiBinaryStream {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual unsigned long long DoWrite(const void* data, unsigned int byteCount) = 0;

    unsigned long long m_uiAbsoluteCurrentPos; // +0x08
};

class NiStream {
public:
    char reserved[0x3a0];
    NiBinaryStream* m_pkOstr; // +0x3a0
};

void FUN_141cd8ea0(NiStream* kStream, const void* value)
{
    NiBinaryStream* out = kStream->m_pkOstr;
    out->m_uiAbsoluteCurrentPos += out->DoWrite(value, 4u);
}
}   // namespace f4m_141cd8ea0

// @f4 0x141cd8ee0
namespace f4m_141cd8ee0 {
extern "C" {
extern const void* const DAT_142e31e98[];
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
}

struct RefCountedHandle_141cd8ee0
{
    virtual void unk00();
    virtual void DeleteThis();

    long refCount;                             
};

struct NodeObject_141cd8ee0
{
    const void* const* vtable;                 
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
    uint64_t unk60;                            
    uint64_t unk68;                            
    uint64_t unk70;                            
    uint64_t unk78;                            
    uint64_t unk80;                            
    uint64_t unk88;                            
    uint64_t unk90;                            
    uint64_t unk98;                            
    uint64_t unkA0;                            
    uint64_t unkA8;                            
    uint64_t unkB0;                            
    uint64_t unkB8;                            
    uint64_t unkC0;                            
    uint64_t unkC8;                            
    uint64_t unkD0;                            
    uint64_t unkD8;                            
    uint64_t unkE0;                            
    uint64_t unkE8;                            
    uint64_t unkF0;                            
    uint64_t unkF8;                            
    uint64_t unk100;                           
    uint64_t unk108;                           
    uint64_t unk110;                           
    uint64_t unk118;                           
    uint64_t unk120;                           
    uint64_t unk128;                           
    uint64_t unk130;                           
    uint64_t unk138;                           
    RefCountedHandle_141cd8ee0* unk140;        
};

void FUN_141cd4a20(NodeObject_141cd8ee0* object);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, void* object, bool flag);

void* FUN_141cd8ee0(NodeObject_141cd8ee0* object, uint32_t flags)
{
    object->vtable = DAT_142e31e98;

    RefCountedHandle_141cd8ee0* oldHandle = object->unk140;
    if (oldHandle)
    {
        object->unk140 = 0;
        long count0 = _InterlockedDecrement(&oldHandle->refCount);
        if (count0 == 0)
            oldHandle->DeleteThis();
    }

    RefCountedHandle_141cd8ee0* nextHandle = object->unk140;
    if (nextHandle)
    {
        if (_InterlockedDecrement(&nextHandle->refCount) == 0)
            nextHandle->DeleteThis();
    }

    FUN_141cd4a20(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141cd8ee0

// @f4 0x141cd8fa0
namespace f4m_141cd8fa0 {
class NiRTTI;
class BSMultiBoundNode;
extern const NiRTTI DAT_14609a070;

// src: RTTI identifies the receiver of FUN_141cd8fa0. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundNode_GetRTTI(const BSMultiBoundNode*)
{
    return &DAT_14609a070;
}
}   // namespace f4m_141cd8fa0

// @f4 0x141cd8fb0
namespace f4m_141cd8fb0 {
struct Obj {
    char m_pad[0x148];
    int m_value;
};

int FUN_141cd8fb0(Obj* self) { return self->m_value; }
}   // namespace f4m_141cd8fb0

// @f4 0x141cd8fc0
namespace f4m_141cd8fc0 {
struct Object
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    float m30;
    float m34;
    float m38;
    int m3c;
    unsigned char m40;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141bafaa0(void*);
void FUN_141bafb00(void*);
void FUN_141bafb60(void*);
void FUN_141bafbc0(void*);

int FUN_141cd8fc0(Object* apArg1)
{
    if (apArg1->m40 != 0)
    {
        FUN_141bafaa0(&apArg1->m8);
        FUN_141bafbc0(&apArg1->m10);
        void* value5 = apArg1->m18;
        if (DAT_1438cce00 != 2)
        {
            void* value3 = apArg1->m18;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value5 = value3;
        }
        FUN_141b0f2e0(DAT_1438cc980, value5, 0);
        FUN_141bafb60(&apArg1->m20);
        FUN_141bafb00(&apArg1->m28);
    }
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m0 = 0;
    apArg1->m30 = DAT_145c08da0;
    apArg1->m34 = DAT_145c08da4;
    (&apArg1->m38)[0] = DAT_145c08da8;
    apArg1->m3c = 0;
    apArg1->m40 = 1;
    return 0;
}
}   // namespace f4m_141cd8fc0
