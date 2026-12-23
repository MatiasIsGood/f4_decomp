// src/f4staging/f4blk_141cf0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

// @f4 0x141cf50a0
namespace f4m_141cf50a0 {
void FUN_141cf50a0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_141cf50a0

// @f4 0x141cf5110
namespace f4m_141cf5110 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141cf5110
{
    explicit ScopedMemoryContext_141cf5110(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141cf5110() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiCloningProcess;
class NiObject;

class BSProceduralLightningController
{
public:
    BSProceduralLightningController() throw();
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSProceduralLightningController* kDest, NiCloningProcess& kCloning) throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    char data08[0x1b0 - 0x8];
};

// src: PC_PDB_2019 0x141cf5110
NiObject* BSProceduralLightningController::CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext_141cf5110 context(0x74);
    BSProceduralLightningController* clone = new BSProceduralLightningController;
    CopyMembers(clone, kCloning);
    return (NiObject*)clone;
}
}   // namespace f4m_141cf5110

// @f4 0x141cf51d0
namespace f4m_141cf51d0 {
class NiCloningProcess;  // src: RTTI

class NiObject  // src: RTTI
{
public:
	NiObject* CreateSharedClone(NiCloningProcess& a_cloning);
};

class NiInterpolator;  // src: RTTI

class NiTimeController : public NiObject  // src: RTTI
{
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
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void SetInterpolator(NiInterpolator* a_interpolator, uint16_t a_index);  // 1B8

	void CopyMembers(NiTimeController* a_dest, NiCloningProcess& a_cloning);
};

class MultiInterpController : public NiTimeController
{
public:
	void FUN_141cf51d0(MultiInterpController* a_dest, NiCloningProcess& a_cloning);

	uint8_t   unk008[0x120];
	NiObject* interpolators[9];  // 128
	uint32_t  unk170;            // 170
	uint16_t  unk174;            // 174
	uint16_t  pad176;            // 176
	uint32_t  unk178;            // 178
	uint32_t  unk17C;            // 17C
	uint32_t  unk180;            // 180
	uint32_t  unk184;            // 184
	uint32_t  unk188;            // 188
	uint32_t  unk18C;            // 18C
	uint32_t  unk190;            // 190
};

void MultiInterpController::FUN_141cf51d0(MultiInterpController* a_dest, NiCloningProcess& a_cloning)
{
	NiTimeController::CopyMembers(a_dest, a_cloning);
	for (uint16_t i = 0; i < 9; ++i) {
		if (interpolators[i])
			a_dest->SetInterpolator(static_cast<NiInterpolator*>(static_cast<void*>(interpolators[i]->CreateSharedClone(a_cloning))), i);
	}
	a_dest->unk170 = unk170;
	a_dest->unk174 = unk174;
	a_dest->unk178 = unk178;
	a_dest->unk17C = unk17C;
	a_dest->unk180 = unk180;
	a_dest->unk184 = unk184;
	a_dest->unk188 = unk188;
	a_dest->unk18C = unk18C;
	a_dest->unk190 = unk190;
}
}   // namespace f4m_141cf51d0

// @f4 0x141cf52d0
namespace f4m_141cf52d0 {
// Loads a procedural lightning controller: its base controller's data, nine links, the two parts at +0x170 and
// +0x178, then one more link.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiStream)
class NiStream
{
public:
    void FUN_141bb9fe0();   // reads one link of the object being loaded
};

// The part at +0x170 of the controller (its type is not named by an allowed source)
struct ProceduralLightningPart170
{
    void FUN_141cdab20(NiStream& stream);

    unsigned char unknown000[0x8];
};

// The part at +0x178 of the controller (its type is not named by an allowed source)
struct ProceduralLightningPart178
{
    void FUN_141cdad00(NiStream& stream);

    unsigned char unknown000[0x8];
};

// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTimeController; NiObject first)
class NiTimeController : public NiObject
{
public:
    void FUN_141ba6580(NiStream& stream);   // NiTimeController::LoadBinary (src: CommonLibF4 NiObject.h, slot 1B)

    unsigned char unknown010[0x38];
};

// src: RTTI (BSProceduralLightningController; NiTimeController first); its parts are named by their offset
class BSProceduralLightningController : public NiTimeController
{
public:
    void LoadBinary(NiStream& stream);   // src: CommonLibF4 NiObject.h (NiObject slot 1B; vtable from the f4decomp symbol map)

    unsigned char unknown048[0x128];
    ProceduralLightningPart170 unknown170;   // 170
    ProceduralLightningPart178 unknown178;   // 178
};

void BSProceduralLightningController::LoadBinary(NiStream& stream)
{
    FUN_141ba6580(stream);
    for (int32_t i = 0; i < 9; ++i)
        stream.FUN_141bb9fe0();
    unknown170.FUN_141cdab20(stream);
    unknown178.FUN_141cdad00(stream);
    stream.FUN_141bb9fe0();
}
}   // namespace f4m_141cf52d0

// @f4 0x141cf5340
namespace f4m_141cf5340 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;     // 0x08
};

class NiStream
{
public:
    NiObject* GetObjectFromLinkID();
};

class NiTimeController
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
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
    virtual void LinkObject(NiStream& arStream);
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
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void SetInterpolator(NiObject* apInterpolator, unsigned short ausIndex);

    char pad08[0x120 - 0x08];
};

// src: RTTI (class name)
// src: PC_PDB_2019 0x141cf5340
class BSProceduralLightningController : public NiTimeController
{
public:
    NiObject* spShaderProperty;     // 0x120

    virtual void LinkObject(NiStream& arStream);
};

void BSProceduralLightningController::LinkObject(NiStream& arStream)
{
    NiTimeController::LinkObject(arStream);
    for (unsigned short i = 0; i < 9; ++i)
        SetInterpolator(arStream.GetObjectFromLinkID(), i);
    NiObject* spNew = arStream.GetObjectFromLinkID();
    NiObject* old = spShaderProperty;
    if (old != spNew)
    {
        if (spNew)
            _InterlockedIncrement(&spNew->m_uiRefCount);
        spShaderProperty = spNew;
        if (old && AtomicDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141cf5340

// @f4 0x141cf53e0
namespace f4m_141cf53e0 {
// Registers the lightning controller with the stream: its base class's objects, then each of its nine
// interpolators and the object at +0x120 when present.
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

// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    bool FUN_141ba66e0(NiStream& stream);   // NiTimeController::RegisterStreamables, the base class's own
};

class NiInterpolator : public NiObject
{
};

// src: RTTI (BSProceduralLightningController); a private stand-in until include/ has the type.
class BSProceduralLightningController : public NiTimeController
{
public:
    bool FUN_141cf53e0(NiStream& stream);

    unsigned char unknown010[0x110];
    NiObject* object120;
    NiInterpolator* interpolators[9];
};

bool BSProceduralLightningController::FUN_141cf53e0(NiStream& stream)
{
    bool result = NiTimeController::FUN_141ba66e0(stream);
    if (result)
    {
        for (uint32_t i = 0; i < 9; ++i)
        {
            if (interpolators[i])
                interpolators[i]->RegisterStreamables(stream);
        }
        if (object120)
            object120->RegisterStreamables(stream);
    }
    return result;
}
}   // namespace f4m_141cf53e0

// @f4 0x141cf5480
namespace f4m_141cf5480 {
// Types not in shared headers (flagged: Q5)

struct NiStream;

struct NiStreamVtable
{
    void* m_slots[11];
    void (*SaveLinkID)(NiStream* arStream, void* pObject);
};

struct NiStream
{
    NiStreamVtable* m_vtable;
};

struct NiPointer_NiInterpolator
{
    void* m_pObject;
};

struct NiPointer_NiShadeProperty
{
    void* m_pObject;
};

struct GenerationParams
{
    int m_pad0;
    int m_pad1;
};

struct ProcessParams
{
    int m_pad;
};

struct BSProceduralLightningController
{
    char pad_0[0x120];
    NiPointer_NiShadeProperty spShaderProperty;   // +0x120
    NiPointer_NiInterpolator InterpolatorA[9];    // +0x128
    GenerationParams GenParams;                    // +0x170
    ProcessParams ProcParams;                      // +0x178
};

void FUN_141ba6730(BSProceduralLightningController* thisPtr, NiStream* arStream);
void FUN_141cdaa90(GenerationParams* params, NiStream* arStream);
void FUN_141cdabe0(ProcessParams* params, NiStream* arStream);

void FUN_141cf5480(BSProceduralLightningController* thisPtr, NiStream* arStream) // BSProceduralLightningController::SaveBinary  src: PDB 1.10.155
{
    FUN_141ba6730(thisPtr, arStream);
    NiPointer_NiInterpolator* InterpolatorA = thisPtr->InterpolatorA;
    for (__int64 i = 9; i != 0; --i)
    {
        arStream->m_vtable->SaveLinkID(arStream, InterpolatorA->m_pObject);
        ++InterpolatorA;
    }
    FUN_141cdaa90(&thisPtr->GenParams, arStream);
    FUN_141cdabe0(&thisPtr->ProcParams, arStream);
    arStream->m_vtable->SaveLinkID(arStream, thisPtr->spShaderProperty.m_pObject);
}
}   // namespace f4m_141cf5480

// @f4 0x141cf5510
namespace f4m_141cf5510 {
// Compares a lightning controller with another one of the same type.

// src: PC_PDB_2019 (class name)
class NiObject {
public:
    virtual ~NiObject();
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
    // src: PC_PDB_2019 0x141b94a90
    virtual bool IsEqual(NiObject* object);

    uint64_t unk08;
};

// src: PC_PDB_2019 (class name)
class NiTimeController : public NiObject {
public:
    // src: PC_PDB_2019 0x141ba6840
    virtual bool IsEqual(NiObject* object);

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

namespace BSProceduralGeometry {
    namespace Lightning {
        // src: PC_PDB_2019 (class name)
        struct GenerationParams {
            uint64_t unk00;
        };

        // src: PC_PDB_2019 (class name)
        struct ProcessParams {
            uint64_t unk00;
        };

        // src: PC_PDB_2019 0x141cdabb0
        bool operator==(const GenerationParams& lhs, const GenerationParams& rhs);
        // src: PC_PDB_2019 0x141cdae20
        bool operator==(const ProcessParams& lhs, const ProcessParams& rhs);
    }
}

// src: PC_PDB_2019 (class name)
class BSProceduralLightningController : public NiTimeController {
public:
    // src: PC_PDB_2019 0x141cf5510
    virtual bool IsEqual(NiObject* object);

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
    NiObject* unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    BSProceduralGeometry::Lightning::GenerationParams generationParams;  // src: reasoned name
    BSProceduralGeometry::Lightning::ProcessParams processParams;        // src: reasoned name
};

// src: PC_PDB_2019 0x141cf5510
bool BSProceduralLightningController::IsEqual(NiObject* object)
{
    BSProceduralLightningController* other = static_cast<BSProceduralLightningController*>(object);

    bool equal = NiTimeController::IsEqual(object);
    equal &= unk128 == other->unk128;
    equal &= unk130 == other->unk130;
    equal &= unk138 == other->unk138;
    equal &= unk140 == other->unk140;
    equal &= unk148 == other->unk148;
    equal &= unk150 == other->unk150;
    equal &= unk158 == other->unk158;
    equal &= unk160 == other->unk160;
    equal &= unk168 == other->unk168;
    equal &= generationParams == other->generationParams;
    equal &= processParams == other->processParams;
    return equal & ((unk120 && unk120->IsEqual(other->unk120)) || (!unk120 && !other->unk120));
}
}   // namespace f4m_141cf5510

// @f4 0x141cf5670
namespace f4m_141cf5670 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141cf5700(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_141cf5670 {
    uint32_t prev;

    AutoTag_141cf5670(uint32_t v)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }

    ~AutoTag_141cf5670()
    {
        DAT_146a8c9c0 = prev;
    }
};

static inline void* GetMemMgr_141cf5670()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0x1b0-byte object under TLS tag 0x74.
// src: reasoned name
void* AllocWithTag_141cf5670()
{
    AutoTag_141cf5670 guard(0x74);
    void* obj = FUN_141b0efd0(GetMemMgr_141cf5670(), 0x1b0, 0, false);
    if (obj) {
        return FUN_141cf5700(obj);
    }
    return 0;
}
}   // namespace f4m_141cf5670

// @f4 0x141cf5dc0
namespace f4m_141cf5dc0 {
// Returns the string "ProcLightningController".  src: STRING "ProcLightningController"
const char* GetProcLightningControllerName()
{
    return "ProcLightningController";
}
}   // namespace f4m_141cf5dc0

// @f4 0x141cf5dd0
namespace f4m_141cf5dd0 {
struct Object;
class Type1_38;

struct Object
{
	char pad00[0x38];
	Type1_38* p38;
};

class Type1_38
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned __int64 V4();
};



unsigned char FUN_141cf5dd0(Object* apThis)
{
	Type1_38* v0 = apThis->p38;
	if (v0)
	{
	unsigned __int64 r0 = v0->V4();
	unsigned __int64 v1 = r0;
	if (v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_141cf5dd0

// @f4 0x141cf5e00
namespace f4m_141cf5e00 {
class BSProceduralLightningController;

unsigned int FUN_141cf5e00(const BSProceduralLightningController*)
{
    return 0x9u;
}
}   // namespace f4m_141cf5e00

// @f4 0x141cf5e10
namespace f4m_141cf5e10 {
extern void *DAT_14384f050[];

void *FUN_141cf5e10(void *, uint16_t index) {
  return index < 9 ? DAT_14384f050[index] : nullptr;
}
}   // namespace f4m_141cf5e10

// @f4 0x141cf5e30
namespace f4m_141cf5e30 {
extern unsigned short DAT_142e1cc04;
extern const char* DAT_14384f050[9];

unsigned short __fastcall fn_141cf5e30(void* a1, const char* name) {
    unsigned short res = DAT_142e1cc04;
    for (unsigned short i = 0; i < 9; ++i) {
        if (strcmp(DAT_14384f050[i], name) == 0) {
            res = i;
        }
    }
    return res;
}
}   // namespace f4m_141cf5e30

// @f4 0x141cf5ea0
namespace f4m_141cf5ea0 {
struct Controller {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0(void* value);
};

void* FUN_141b41fe0(void* key);

// FUN_141cf5ea0: BSProceduralLightningController virtual function slot 53; converts its argument and forwards it to slot 52.  src: RTTI (class and slot), placeholder name
void FUN_141cf5ea0(Controller* self, void* key)
{
    void* value = FUN_141b41fe0(key);
    self->unk1a0(value);
}
}   // namespace f4m_141cf5ea0

// @f4 0x141cf5ed0
namespace f4m_141cf5ed0 {
// The controller's interpolator at an index.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
};

// src: RTTI (BSProceduralLightningController); its nine interpolators as the NIF format lists them (src: nif.xml
// (NifTools), Interpolator 1 to 9), held as one array named in our own words.
class BSProceduralLightningController : public NiObject
{
public:
    NiInterpolator* FUN_141cf5ed0(uint16_t index) const;

    unsigned char unknown010[0x118];
    NiInterpolator* interpolators[9];   // 128
};

NiInterpolator* BSProceduralLightningController::FUN_141cf5ed0(uint16_t index) const
{
    return interpolators[index];
}
}   // namespace f4m_141cf5ed0

// @f4 0x141cf5ef0
namespace f4m_141cf5ef0 {
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Table
{
    uint8_t unknown000[0x128];
    RefCounted* objects[1];
};

void FUN_141cf5ef0(Table* table, RefCounted* object, uint16_t index)
{
    RefCounted*& slot = table->objects[index];
    RefCounted* previous = slot;
    if (previous != object)
    {
        if (object != NULL)
            _InterlockedIncrement(&object->refCount);
        slot = object;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown008();
        }
    }
}
}   // namespace f4m_141cf5ef0

// @f4 0x141cf5f30
namespace f4m_141cf5f30 {
class BSProceduralLightningController;

int FUN_141cf5f30(const BSProceduralLightningController*)
{
    return 0;
}
}   // namespace f4m_141cf5f30

// @f4 0x141cf5f40
namespace f4m_141cf5f40 {
class BSProceduralLightningController;

void FUN_141cf5f40(BSProceduralLightningController*)
{
}
}   // namespace f4m_141cf5f40

// @f4 0x141cf5f50
namespace f4m_141cf5f50 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
void* AllocateDefaultAlignedBytes(size_t size);

void* FUN_141c253a0(void* memory, uint8_t flag, float value, uint8_t flag2);
void* FUN_141c31560(void* memory, uint8_t flag, float value, uint8_t flag2);

void* FUN_141cf5f50(void* context, uint16_t type, uint8_t flag, void* unused, float value, uint8_t flag2)
{
    int kind = type;
    if (kind >= 0) {
        if (kind > 1) {
            if (kind <= 8) {
                void* memory = AllocateDefaultAlignedBytes(0x50);
                if (memory)
                    return FUN_141c253a0(memory, flag, value, flag2);
            }
        } else {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, false);
            if (memory)
                return FUN_141c31560(memory, flag, value, flag2);
        }
    }
    return 0;
}
}   // namespace f4m_141cf5f50
