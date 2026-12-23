// src/f4staging/f4blk_141c10000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stddef.h>
#include <stdint.h>

// @f4 0x141c1b020
namespace f4m_141c1b020 {
struct Target_141c1b020
{
	char pad00[0x10];
	uint64_t key;              // 0x10
};

struct Entry_141c1b020
{
	char pad00[8];
	Target_141c1b020* target;  // 0x08
};

struct Controller_141c1b020
{
	char pad00[0x50];
	uint16_t count;            // 0x50
	char pad52[6];
	Entry_141c1b020** entries; // 0x58

	uint16_t FUN_141c1b020(const uint64_t* key);
};

extern uint16_t DAT_142e1cc04;   // invalid index

uint16_t Controller_141c1b020::FUN_141c1b020(const uint64_t* key)
{
	for (uint16_t i = 0; (int)i < (int)count; ++i)
	{
		Target_141c1b020* t = entries[i]->target;
		if (t && t->key == *key)
			return i;
	}
	return DAT_142e1cc04;
}
}   // namespace f4m_141c1b020

// @f4 0x141c1b080
namespace f4m_141c1b080 {
struct EntryTable_141c1b080
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* entries;
};

struct Entry_141c1b080
{
    uint64_t unk00;
    uint64_t unk08;
};

Entry_141c1b080* FUN_141c1b080(const EntryTable_141c1b080* table, uint16_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return (Entry_141c1b080*)((uint8_t*)table->entries + scaled * 16);
}
}   // namespace f4m_141c1b080

// @f4 0x141c1b0a0
namespace f4m_141c1b0a0 {
// Does nothing (an empty override or callback).
void FUN_141c1b0a0()
{
}
}   // namespace f4m_141c1b0a0

// @f4 0x141c1b0b0
namespace f4m_141c1b0b0 {
// src: reasoned. One interpolator held inline by the controller (80 bytes); vtable slot 53 updates it with the time
// and weight the controller was given.
class TreadInterpolator {
public:
    virtual ~TreadInterpolator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Update(float time, float weight);

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
};

// src: RTTI (.?AVBSMultiTargetTreadTransfController@@); fields from this function
class BSMultiTargetTreadTransfController {
public:
    virtual ~BSMultiTargetTreadTransfController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    TreadInterpolator* interpolators;  // 48
    uint16_t interpolatorCount;  // 50
};

// src: RTTI (slot 61 of BSMultiTargetTreadTransfController's vtable) and a reasoned name. Passes the update on to every interpolator it holds.
void UpdateInterpolators(BSMultiTargetTreadTransfController* controller, float time, float weight)
{
    for (uint16_t i = 0; i < controller->interpolatorCount; ++i) {
        controller->interpolators[i].Update(time, weight);
    }
}
}   // namespace f4m_141c1b0b0

// @f4 0x141c1b130
namespace f4m_141c1b130 {
struct EntryTable_141c1b130
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* entries;
};

struct Entry_141c1b130
{
    uint64_t unk00;
    uint64_t unk08;
};

Entry_141c1b130* FUN_141c1b130(const EntryTable_141c1b130* table, uint16_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return (Entry_141c1b130*)((uint8_t*)table->entries + scaled * 16);
}
}   // namespace f4m_141c1b130

// @f4 0x141c1b150
namespace f4m_141c1b150 {
// Does nothing (an empty override or callback).
void FUN_141c1b150()
{
}
}   // namespace f4m_141c1b150

// @f4 0x141c1b160
namespace f4m_141c1b160 {
// Virtual slot 58 of BSMultiTargetTreadTransfController: a stub that always
// reports zero. It reads no state and takes no effective argument.
int FUN_141c1b160()
{
    return 0;
}
}   // namespace f4m_141c1b160

// @f4 0x141c1b170
namespace f4m_141c1b170 {
// src: PC_PDB_2019 (Gamebryo memory)
void NiFree(void* apMemory);

// src: PC_PDB_2019 (BSBlendTreadTransfInterpolator)
class BSBlendTreadTransfInterpolator
{
public:
    virtual ~BSBlendTreadTransfInterpolator();

    static void operator delete[](void* apMemory) { ::operator delete[](apMemory); }
};

// src: PC_PDB_2019 (BSMultiTargetTreadTransfController : NiInterpController)
class BSMultiTargetTreadTransfController
{
public:
    class LinkAVObj;

    void ReAllocateStorage(unsigned short ausCount, unsigned short ausLinkCount);

protected:
    void AllocateStorage(unsigned short ausCount, unsigned short ausLinkCount);

public:
    char unk00[0x48];
    BSBlendTreadTransfInterpolator* BlendInterpsA;      // 48
    unsigned short usNumInterps;                        // 50
    LinkAVObj** pLinksA;                                // 58
    unsigned short usNumLinks;                          // 60
};

// src: PC_PDB_2019 0x141c1b170
void BSMultiTargetTreadTransfController::ReAllocateStorage(unsigned short ausCount, unsigned short ausLinkCount)
{
    unsigned short usOldCount = usNumInterps;
    if (usOldCount < ausCount) {
        LinkAVObj** pOldLinks = pLinksA;
        delete[] BlendInterpsA;
        BlendInterpsA = 0;
        pLinksA = 0;
        AllocateStorage(ausCount, ausLinkCount);
        for (unsigned short i = 0; i < usOldCount; ++i)
            pLinksA[i] = pOldLinks[i];
        NiFree(pOldLinks);
    }
}
}   // namespace f4m_141c1b170

// @f4 0x141c1b3e0
namespace f4m_141c1b3e0 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node DAT_145c08f38;

bool FUN_141c1b3e0(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &DAT_145c08f38)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_141c1b3e0

// @f4 0x141c1b430
namespace f4m_141c1b430 {
// FUN_141c1b430: calls virtual function 51 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c1b430 {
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
    virtual void Unk33();  // 198
};

struct Object_141c1b430 {
    uint64_t unk00;  // 00

    void FUN_141c1b430(Inner_141c1b430* a_object);
};

void Object_141c1b430::FUN_141c1b430(Inner_141c1b430* a_object)
{
    a_object->Unk33();
}
}   // namespace f4m_141c1b430

// @f4 0x141c1b450
namespace f4m_141c1b450 {
void FUN_141c1a780();

void FUN_141c1b450(void)
{
    FUN_141c1a780();
    return;
}
}   // namespace f4m_141c1b450

// @f4 0x141c1b460
namespace f4m_141c1b460 {
struct Object
{
	unsigned short u0;
	char pad02[0x6];
	unsigned __int64 u8;
	unsigned __int64 u10;
};


Object* FUN_141c1b460(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_141c1b460

// @f4 0x141c1b480
namespace f4m_141c1b480 {
typedef uint64_t code_t(...);


extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c2b800(uint64_t *a1);
void FUN_141c2b800(void);

void * FUN_141c1b480(void *a1,uint32_t a2)
{
  int i1;
  void *pv2;
  
  if ((a2 & 2) != 0) {
    i1 = *(int *)((int64_t)a1 + -8);
    pv2 = (void *)((int64_t)i1 * 0x50 + (int64_t)a1);
    while (i1 = i1 + -1, i1 >= 0) {
      pv2 = (void *)((int64_t)pv2 + -0x50);
      FUN_141c2b800((uint64_t *)(pv2));
    }
    if ((a2 & 1) != 0) {
      if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
      }
      FUN_141b0f2e0(&DAT_1438cc980,(void *)((int64_t)a1 + -8),0);
    }
    return (void *)((int64_t)a1 + -8);
  }
  FUN_141c2b800();
  if ((a2 & 1) != 0) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980,a1,0);
  }
  return a1;
}
}   // namespace f4m_141c1b480

// @f4 0x141c1b570
namespace f4m_141c1b570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c1a9e0(void*, int);

void* FUN_141c1b570(void* apArg1, int apArg2)
{
    FUN_141c1a9e0(apArg1, apArg2);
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
}   // namespace f4m_141c1b570

// @f4 0x141c1b5d0
namespace f4m_141c1b5d0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a818;

class BSMultiTargetTreadTransfController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiTargetTreadTransfController::GetRTTI() const
{
    return &DAT_145c0a818;
}
}   // namespace f4m_141c1b5d0

// @f4 0x141c1b5e0
namespace f4m_141c1b5e0 {
struct Self141c1b5e0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float value;
};

// src: reasoned - float accessor at offset 0x48
float FUN_141c1b5e0(Self141c1b5e0* self)
{
    return self->value;
}
}   // namespace f4m_141c1b5e0

// @f4 0x141c1b5f0
namespace f4m_141c1b5f0 {
void FUN_141ba6410();

void FUN_141c1b5f0(void)
{
    FUN_141ba6410();
    return;
}
}   // namespace f4m_141c1b5f0

// @f4 0x141c1b600
namespace f4m_141c1b600 {
void FUN_141ba6580();

void FUN_141c1b600(void)
{
    FUN_141ba6580();
    return;
}
}   // namespace f4m_141c1b600

// @f4 0x141c1b610
namespace f4m_141c1b610 {
void FUN_141ba6680();

void FUN_141c1b610(void)
{
    FUN_141ba6680();
    return;
}
}   // namespace f4m_141c1b610

// @f4 0x141c1b620
namespace f4m_141c1b620 {
void FUN_141ba66e0();

void FUN_141c1b620(void)
{
    FUN_141ba66e0();
    return;
}
}   // namespace f4m_141c1b620

// @f4 0x141c1b630
namespace f4m_141c1b630 {
void FUN_141ba6730();

void FUN_141c1b630(void)
{
    FUN_141ba6730();
    return;
}
}   // namespace f4m_141c1b630

// @f4 0x141c1b640
namespace f4m_141c1b640 {
void FUN_141ba6840();

void FUN_141c1b640(void)
{
    FUN_141ba6840();
    return;
}
}   // namespace f4m_141c1b640

// @f4 0x141c1b650
namespace f4m_141c1b650 {
// Resets the controller's key time range to zero, unless a controller manager controls it.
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

// CommonLibF4 NiFlags.h's flag holder, with a bit test of our own.
template <class Integral, class Owner>
class NiTFlags
{
public:
    bool IsSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    Integral flags;
};

class NiObjectNET;

// src: RTTI (NiTimeController); fields after CommonLibF4 NiTimeController.h and NiFlags.h; the flag bit as the NIF format
// names it (src: nif.xml (NifTools), TimeControllerFlags: Manager Controlled, bit 5)
class NiTimeController : public NiObject
{
public:
    enum
    {
        kManagerControlled = 5
    };

    NiTFlags<uint16_t, NiTimeController> flags;   // 010
    unsigned char unknown012[0xA];
    float loKeyTime;    // 01C
    float hiKeyTime;    // 020
};

// src: RTTI (NiInterpController)
class NiInterpController : public NiTimeController
{
public:
    void FUN_141c1b650();
};

void NiInterpController::FUN_141c1b650()
{
    if (!flags.IsSet(kManagerControlled))
    {
        loKeyTime = 0.0f;
        hiKeyTime = 0.0f;
    }
}
}   // namespace f4m_141c1b650

// @f4 0x141c1b670
namespace f4m_141c1b670 {
// NiMultiTargetTransformController is not in the shared headers yet;
// declare only what virtual slot 57 needs.
class NiMultiTargetTransformController {
public:
    virtual int FUN_141c1b670();
};

// Virtual slot 57: unconditionally reports zero.
int NiMultiTargetTransformController::FUN_141c1b670()
{
    return 0;
}
}   // namespace f4m_141c1b670

// @f4 0x141c1b680
namespace f4m_141c1b680 {
class NiNode;
class BSGeometry;
class NiTimeController;

// Run-time type information: a name and the base class's record.  src: PC_PDB_2019 (class and member names)
class NiRTTI {
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PC_PDB_2019 (class name).  Reasoned: GetRTTI slot 2, the node and geometry casts at slots 4 and 8.
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class and member names)
inline bool NiIsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
{
    if (!pkObject) {
        return false;
    }
    const NiRTTI* pkObjRTTI = pkObject->GetRTTI();
    while (pkObjRTTI) {
        if (pkObjRTTI == pkRTTI) {
            return true;
        }
        pkObjRTTI = pkObjRTTI->GetBaseRTTI();
    }
    return false;
}

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class and member names)
class NiObjectNET : public NiObject {
public:
    NiTimeController* GetControllers() const { return m_spControllers; }

    void* m_kName;
    NiPointer<NiTimeController> m_spControllers;
    void* pExtra;
};

// src: PC_PDB_2019 (class name)
class NiAVObject : public NiObjectNET {
};

// src: PC_PDB_2019 (class name)
class NiProperty : public NiObjectNET {
};

// src: PC_PDB_2019 (class and member names)
class NiTimeController : public NiObject {
public:
    NiTimeController* GetNext() const { return m_spNext; }

    uint8_t unk10[0x40 - 0x10];
    NiPointer<NiTimeController> m_spNext;
};

// NiInterpController::ms_RTTI (unnamed data)
extern const NiRTTI DAT_145c0a830;

// src: PC_PDB_2019 (class and member names)
class NiInterpController : public NiTimeController {
public:
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual void VirtualFunction60();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);   // slot 61

    static void GuaranteeTimeRange(NiAVObject* pkObject, float fStartTime, float fEndTime);
};

// src: PC_PDB_2019 (class name).  Reasoned: the two property pointers at +0x130.
class BSGeometry : public NiAVObject {
public:
    uint8_t unk28[0x130 - 0x28];
    NiPointer<NiProperty> m_spProperties[2];
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

// src: PC_PDB_2019 (class and member names)
class NiNode : public NiAVObject {
public:
    uint8_t unk28[0x120 - 0x28];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

// src: PC_PDB_2019 0x141c1b680
void NiInterpController::GuaranteeTimeRange(NiAVObject* pkObject, float fStartTime, float fEndTime)
{
    for (NiTimeController* pkControl = pkObject->GetControllers(); pkControl; pkControl = pkControl->GetNext()) {
        NiInterpController* pkInterpCtlr =
            NiIsKindOf(&DAT_145c0a830, pkControl) ? static_cast<NiInterpController*>(pkControl) : nullptr;
        if (pkInterpCtlr) {
            pkInterpCtlr->GuaranteeTimeRange(fStartTime, fEndTime);
        }
    }

    BSGeometry* pkGeometry = pkObject->IsGeometry();
    if (pkGeometry) {
        for (int i = 0; i < 2; ++i) {
            NiProperty* pkProperty = pkGeometry->m_spProperties[i];
            if (pkProperty) {
                for (NiTimeController* pkControl = pkProperty->GetControllers(); pkControl;
                     pkControl = pkControl->GetNext()) {
                    NiInterpController* pkInterpCtlr =
                        NiIsKindOf(&DAT_145c0a830, pkControl) ? static_cast<NiInterpController*>(pkControl) : nullptr;
                    if (pkInterpCtlr) {
                        pkInterpCtlr->GuaranteeTimeRange(fStartTime, fEndTime);
                    }
                }
            }
        }
    }

    NiNode* pkNode = pkObject->IsNode();
    if (pkNode) {
        for (unsigned int i = 0; i < pkNode->m_kChildren.GetSize(); i++) {
            NiAVObject* pkChild = pkNode->m_kChildren.GetAt(i);
            if (pkChild) {
                GuaranteeTimeRange(pkChild, fStartTime, fEndTime);
            }
        }
    }
}
}   // namespace f4m_141c1b680

// @f4 0x141c1b820
namespace f4m_141c1b820 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned short u10;
};

extern void* DAT_142e1cc38[];
void FUN_141ba68d0();

Object* FUN_141c1b820(Object* apThis)
{
	FUN_141ba68d0();
	apThis->pVtable = DAT_142e1cc38;
	apThis->u10 = apThis->u10 & 0xffdf;
	return apThis;
}
}   // namespace f4m_141c1b820

// @f4 0x141c1b850
namespace f4m_141c1b850 {
// NiInterpController::`scalar deleting destructor'  // src: RTTI (NiInterpController vtable slot 0)
// Destroys the controller and, when the low flag bit is set, returns its
// memory to the shared memory manager pool.

struct NiInterpController;

void FUN_141ba6950(NiInterpController* self);
void FUN_141b0f450(void* manager, unsigned int* initFence);
void FUN_141b0f2e0(void* manager, void* block, bool freeMemory);

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void* FUN_141c1b850(NiInterpController* self, unsigned int flags)
{
    FUN_141ba6950(self);

    if ((flags & 1) != 0)
    {
        // The pool must be fully initialized before it can take a block back.
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_141c1b850

// @f4 0x141c1b8c0
namespace f4m_141c1b8c0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a830;

class NiInterpController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiInterpController::GetRTTI() const
{
    return &DAT_145c0a830;
}
}   // namespace f4m_141c1b8c0

// @f4 0x141c1b8d0
namespace f4m_141c1b8d0 {
unsigned __int64 FUN_141c1b8d0(const unsigned __int64* values, unsigned int index)
{
    return values[static_cast<unsigned __int64>(index) + 38];
}
}   // namespace f4m_141c1b8d0
