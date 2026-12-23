// src/f4staging/f4blk_141c20000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c26010
namespace f4m_141c26010 {
// addr: 0x141c26010
// src: reasoned from listing: virtual slot-2 getter, linked-list walk to a static sentinel

struct ChainNode141c26010
{
    void*                field0;   // +0x00
    ChainNode141c26010*  next;     // +0x08
};

extern ChainNode141c26010 DAT_145c08f38;

struct QueryObj141c26010
{
    virtual void vf0();
    virtual void vf1();
    virtual ChainNode141c26010* getNode();
};

bool FUN_141c26010(void* unused, QueryObj141c26010* p)
{
    if (!p)
        return false;
    ChainNode141c26010* cur = p->getNode();
    if (!cur)
        return false;
    do
    {
        if (cur == &DAT_145c08f38)
            return true;
        cur = cur->next;
    } while (cur);
    return false;
}
}   // namespace f4m_141c26010

// @f4 0x141c26060
namespace f4m_141c26060 {
struct Target_141c26060 {
    uint64_t unk00;   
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
    uint8_t flag;     
};

struct Node_141c26060 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint64_t unk30;   
    Target_141c26060* target; 
};

void FUN_141c26060(const Node_141c26060* node, uint8_t* out)
{
    *out = ~node->target->flag & 1;
}
}   // namespace f4m_141c26060

// @f4 0x141c26080
namespace f4m_141c26080 {
void FUN_141c25e70();

void FUN_141c26080(void)
{
    FUN_141c25e70();
    return;
}
}   // namespace f4m_141c26080

// @f4 0x141c26090
namespace f4m_141c26090 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141ba6950(void* apThis);

void FUN_141c26090(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x48);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	FUN_141ba6950(apThis);
}
}   // namespace f4m_141c26090

// @f4 0x141c260c0
namespace f4m_141c260c0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141ba6950(void* apThis);

void FUN_141c260c0(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x48);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	FUN_141ba6950(apThis);
}
}   // namespace f4m_141c260c0

// @f4 0x141c260f0
namespace f4m_141c260f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiInterpController;

void FUN_141ba6950(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiVisControllerMemberRef {
public:
    virtual ~NiVisControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiVisController@@); the reference it holds at +0x48
struct NiVisControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiVisControllerMemberRef* member;  // 48
};

// src: RTTI (slot 0 of NiVisController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiVisControllerDtorView* object, unsigned int flags)
{
    NiVisControllerMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_141ba6950(reinterpret_cast<NiInterpController*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141c260f0

// @f4 0x141c26160
namespace f4m_141c26160 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a948;

class NiVisController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiVisController::GetRTTI() const
{
    return &DAT_145c0a948;
}
}   // namespace f4m_141c26160

// @f4 0x141c26170
namespace f4m_141c26170 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e1e9f8[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void FUN_141c1fb10(void* mem);
void FUN_141c1f7e0(void* self, void* prop, void* arg);
}

struct _141c26170_Tls {
    uint32_t prev;
    _141c26170_Tls(uint32_t v) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = v;
    }
    ~_141c26170_Tls() {
        DAT_146a8c9c0 = prev;
    }
};

struct _141c26170_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c26170(void* self, void* arg) {
    _141c26170_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c26170_Obj* obj = (_141c26170_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x50, 0, false);
    if (obj) {
        FUN_141c1fb10(obj);
        obj->vtbl = DAT_142e1e9f8;
    } else {
        obj = 0;
    }
    FUN_141c1f7e0(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c26170

// @f4 0x141c26250
namespace f4m_141c26250 {
void FUN_141c1f850();

void FUN_141c26250(void)
{
    FUN_141c1f850();
    return;
}
}   // namespace f4m_141c26250

// @f4 0x141c26260
namespace f4m_141c26260 {
void FUN_141c1f8b0();

void FUN_141c26260(void)
{
    FUN_141c1f8b0();
    return;
}
}   // namespace f4m_141c26260

// @f4 0x141c26270
namespace f4m_141c26270 {
void FUN_141c1f8c0();

void FUN_141c26270(void)
{
    FUN_141c1f8c0();
    return;
}
}   // namespace f4m_141c26270

// @f4 0x141c26280
namespace f4m_141c26280 {
void FUN_141c1f910();

void FUN_141c26280(void)
{
    FUN_141c1f910();
    return;
}
}   // namespace f4m_141c26280

// @f4 0x141c26290
namespace f4m_141c26290 {
unsigned char FUN_141c1f950();

bool FUN_141c26290()
{
    unsigned char result = FUN_141c1f950();
    return result != 0;
}
}   // namespace f4m_141c26290

// @f4 0x141c262b0
namespace f4m_141c262b0 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e1e9f8[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141c1fb10(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoTag_141c262b0 {
    uint32_t prev;
    AutoTag_141c262b0(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_141c262b0() {
        DAT_146a8c9c0 = prev;
    }
};

struct CreatedObj_141c262b0 {
    void* vtbl;
};

static inline void* GetMemMgr_141c262b0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiTransformController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiTransformController_141c262b0()
{
    AutoTag_141c262b0 guard(0x74);
    CreatedObj_141c262b0* obj = (CreatedObj_141c262b0*)FUN_141b0efd0(GetMemMgr_141c262b0(), 0x50, 0, false);
    if (obj) {
        FUN_141c1fb10(obj);
        obj->vtbl = DAT_142e1e9f8;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c262b0

// @f4 0x141c26360
namespace f4m_141c26360 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e1e9f8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c26360();
};
// Base class constructor.
void FUN_141c1fb10(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c26360()
{
    FUN_141c1fb10(this);
    vftable = DAT_142e1e9f8;
    return this;
}
}   // namespace f4m_141c26360

// @f4 0x141c26510
namespace f4m_141c26510 {
class NiTransformController;

bool FUN_141c26510(const NiTransformController*)
{
    return true;
}
}   // namespace f4m_141c26510

// @f4 0x141c26650
namespace f4m_141c26650 {
// src: PC_PDB_2019 (NiRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;          // 00
    const NiRTTI* m_pkBaseRTTI;    // 08
};

// NiTransformInterpolator::ms_RTTI
extern const NiRTTI DAT_145c0a8c8;

// src: Gamebryo (NiObject, the first virtual functions)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        for (const NiRTTI* pkTmp = GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI())
        {
            if (pkTmp == pkRTTI)
                return true;
        }
        return false;
    }

    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return 0;
        return pkObject->IsKindOf(pkRTTI) ? (NiObject*)pkObject : 0;
    }

    unsigned int m_uiRefCount;  // 08 (NiRefObject)
};

// src: Gamebryo (NiPoint3)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    float x;
    float y;
    float z;
};

// src: Gamebryo (NiMatrix3; the game's rows are padded to four floats)
class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

// src: Gamebryo (NiQuaternion)
class NiQuaternion
{
public:
    void FromRotation(const NiMatrix3& kRot);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: Gamebryo (NiQuatTransform)
class NiQuatTransform
{
public:
    NiQuatTransform(NiPoint3 kTranslate, const NiQuaternion& kRotate, float fScale)
        : m_kTranslate(kTranslate), m_kRotate(kRotate), m_fScale(fScale) {}
    NiQuatTransform(const NiQuatTransform& kOther)
        : m_kTranslate(kOther.m_kTranslate), m_kRotate(kOther.m_kRotate), m_fScale(kOther.m_fScale) {}

    NiPoint3 m_kTranslate;      // 00
    NiQuaternion m_kRotate;     // 0c
    float m_fScale;             // 1c
};

// src: Gamebryo (NiTransform)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;         // 00
    NiPoint3 m_Translate;       // 30
    float m_fScale;             // 3c
};

// src: Gamebryo (NiObjectNET / NiAVObject, reduced to the local transform)
class NiObjectNET : public NiObject
{
};

class NiAVObject : public NiObjectNET
{
public:
    const NiMatrix3& GetRotate() const { return m_kLocal.m_Rotate; }
    const NiPoint3& GetTranslate() const { return m_kLocal.m_Translate; }
    float GetScale() const { return m_kLocal.m_fScale; }

    void* m_pkParent;           // 10
    void* m_spCollisionObject;  // 18
    void* m_pkWorldBound;       // 20
    void* m_pkExtraData;        // 28 (game layout, reduced)
    NiTransform m_kLocal;       // 30
};

// src: Gamebryo (NiInterpolator)
class NiInterpolator : public NiObject
{
public:
    float m_fLastTime;          // 10
};

// src: Gamebryo (NiTransformInterpolator)
class NiTransformInterpolator : public NiInterpolator
{
public:
    static NiTransformInterpolator* DynamicCast(const NiObject* pkObject)
    {
        return (NiTransformInterpolator*)NiObject::DynamicCast(&DAT_145c0a8c8, pkObject);
    }

    void SetPoseValue(NiQuatTransform kPoseValue);
};

// src: Gamebryo (NiTimeController, the target)
class NiTimeController : public NiObject
{
public:
    unsigned short m_uFlags;    // 10
    float m_fFrequency;         // 14
    float m_fPhase;             // 18
    float m_fLoKeyTime;         // 1c
    float m_fHiKeyTime;         // 20
    float m_fStartTime;         // 24
    float m_fLastTime;          // 28
    float m_fWeightedLastTime;  // 2c
    float m_fScaledTime;        // 30
    NiObjectNET* m_pkTarget;    // 38
};

// src: PC_PDB_2019 (NiTransformController : NiSingleInterpController)
class NiTransformController : public NiTimeController
{
public:
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex);
};

// src: PC_PDB_2019 0x141c26650 (Gamebryo/CoreLibs/NiAnimation/NiTransformController.cpp)
// Sets the transform interpolator's pose to the target's current local transform.
void NiTransformController::SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex)
{
    NiTransformInterpolator* pkTransformInterp = NiTransformInterpolator::DynamicCast(pkInterp);
    NiAVObject* pkAVObject = (NiAVObject*)m_pkTarget;

    NiQuaternion kRotate;
    kRotate.FromRotation(pkAVObject->GetRotate());
    NiQuatTransform kValue(pkAVObject->GetTranslate(), kRotate, pkAVObject->GetScale());
    pkTransformInterp->SetPoseValue(kValue);
}
}   // namespace f4m_141c26650

// @f4 0x141c26740
namespace f4m_141c26740 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned int FUN_141c26960(unsigned __int64, unsigned int, float, unsigned int);
unsigned int FUN_141c24810(unsigned __int64, unsigned int, float, unsigned int);

unsigned int FUN_141c26740(void*, void*, unsigned char auiArg2, unsigned char auiArg3, float afArg4, unsigned char auiArg5)
{
	if ((unsigned char)auiArg3)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x78, 0, false);
	if (!r1)
	{
	return 0;
	}
	return FUN_141c26960(r1, (unsigned char)((unsigned char)auiArg2), afArg4, (unsigned char)auiArg5);

	}
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r4 = (unsigned __int64)DAT_1438cc980.Allocate(0x48, 0, false);
	if (r4)
	{
	return FUN_141c24810(r4, (unsigned char)((unsigned char)auiArg2), afArg4, (unsigned char)auiArg5);

	}
	return 0;
}
}   // namespace f4m_141c26740

// @f4 0x141c26810
namespace f4m_141c26810 {
// Tells whether an object can be driven by this controller: true when the object's runtime type is NiAVObject or
// derives from it, found by walking the object's NiRTTI chain up to the root.
// Skyrim SE counterpart: NiTransformController::IsValidTransformTarget (skyrim_decomp, CC0)

// Gamebryo's runtime type record (layout after CommonLibF4 NiRTTI.h).
class NiRTTI
{
public:
    const char* name;
    NiRTTI* baseRTTI;
};

// NiAVObject's NiRTTI (src: CommonLibF4 Ni_RTTI::NiAVObject, id 317000)
extern NiRTTI DAT_145c08f38;

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void DeleteThis();               // src: CommonLibF4 NiRefObject.h, slot 01
    virtual const NiRTTI* GetRTTI() const;   // src: CommonLibF4 NiObject.h, slot 02
};

// src: RTTI (NiTransformController); a private stand-in until include/ has the type.
class NiTransformController
{
public:
    bool FUN_141c26810(const NiObjectNET* target) const;
};

bool NiTransformController::FUN_141c26810(const NiObjectNET* target) const
{
    if (target)
    {
        for (const NiRTTI* rtti = target->GetRTTI(); rtti; rtti = rtti->baseRTTI)
        {
            if (rtti == &DAT_145c08f38)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_141c26810

// @f4 0x141c26860
namespace f4m_141c26860 {
// FUN_141c26860: calls virtual function 51 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c26860 {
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

struct Object_141c26860 {
    uint64_t unk00;  // 00

    void FUN_141c26860(Inner_141c26860* a_object);
};

void Object_141c26860::FUN_141c26860(Inner_141c26860* a_object)
{
    a_object->Unk33();
}
}   // namespace f4m_141c26860

// @f4 0x141c26880
namespace f4m_141c26880 {
void FUN_141c262b0();

void FUN_141c26880(void)
{
    FUN_141c262b0();
    return;
}
}   // namespace f4m_141c26880

// @f4 0x141c26890
namespace f4m_141c26890 {
uint64_t FUN_141c26b80(float, float);

extern float DAT_14384a538;
extern float DAT_14384a53c;
extern float DAT_14384a540;
extern uint32_t DAT_145c0a848;
extern uint32_t DAT_145c0a84c;
extern uint32_t DAT_145c0a850;
extern uint32_t DAT_145c0a854;
extern float DAT_142e1ce4c;

uint64_t FUN_141c26890(uint64_t arg1)
{
    const float value1 = DAT_14384a538;
    *reinterpret_cast<float*>(arg1 + 0x4) = value1;
    const float value3 = DAT_14384a53c;
    *reinterpret_cast<float*>(arg1 + 0x8) = value3;
    const float value5 = DAT_14384a540;
    *reinterpret_cast<float*>(arg1 + 0xc) = value5;
    const uint32_t value7 = DAT_145c0a848;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value7;
    const uint32_t value9 = DAT_145c0a84c;
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value9;
    const uint32_t value11 = DAT_145c0a850;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value11;
    const uint32_t value13 = DAT_145c0a854;
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value13;
    const float value15 = DAT_142e1ce4c;
    *reinterpret_cast<float*>(arg1 + 0x20) = value15;
    const float value17 = DAT_14384a538;
    *reinterpret_cast<float*>(arg1 + 0x24) = value17;
    const float value19 = DAT_14384a53c;
    *reinterpret_cast<float*>(arg1 + 0x28) = value19;
    const float value21 = DAT_14384a540;
    *reinterpret_cast<float*>(arg1 + 0x2c) = value21;
    const uint32_t value23 = DAT_145c0a848;
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value23;
    const uint32_t value25 = DAT_145c0a84c;
    *reinterpret_cast<uint32_t*>(arg1 + 0x34) = value25;
    const uint32_t value27 = DAT_145c0a850;
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value27;
    const uint32_t value29 = DAT_145c0a854;
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value29;
    const float value31 = DAT_142e1ce4c;
    *reinterpret_cast<float*>(arg1 + 0x40) = value31;
    FUN_141c26b80(value31, value21);
    return arg1;
}
}   // namespace f4m_141c26890

// @f4 0x141c26a80
namespace f4m_141c26a80 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141ba6950(void* apThis);

void FUN_141c26a80(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x48);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	FUN_141ba6950(apThis);
}
}   // namespace f4m_141c26a80

// @f4 0x141c26ab0
namespace f4m_141c26ab0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c27c80(void*, int);

void* FUN_141c26ab0(void* apArg1, int apArg2)
{
    FUN_141c27c80(apArg1, apArg2);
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
}   // namespace f4m_141c26ab0

// @f4 0x141c26b10
namespace f4m_141c26b10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiInterpController;

void FUN_141ba6950(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiTransformControllerMemberRef {
public:
    virtual ~NiTransformControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiTransformController@@); the reference it holds at +0x48
struct NiTransformControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiTransformControllerMemberRef* member;  // 48
};

// src: RTTI (slot 0 of NiTransformController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTransformControllerDtorView* object, unsigned int flags)
{
    NiTransformControllerMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_141ba6950(reinterpret_cast<NiInterpController*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141c26b10

// @f4 0x141c26b80
namespace f4m_141c26b80 {
// src: PC_PDB_2019 0x141c26b80 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members, SetX and its parameter)
class NiQuaternion
{
public:
    void SetX(float fX) { m_fX = fX; }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PDB 1.10.155 (members, the validity setters, MakeInvalid and their parameters); a part is invalid when its first
// value is -FLT_MAX
class NiQuatTransform
{
public:
    void SetTranslateValid(bool bValid)
    {
        if (!bValid)
            m_kTranslate.x = -FLT_MAX;
    }
    void SetRotateValid(bool bValid)
    {
        if (!bValid)
            m_kRotate.SetX(-FLT_MAX);
    }
    void SetScaleValid(bool bValid)
    {
        if (!bValid)
            m_fScale = -FLT_MAX;
    }
    void MakeInvalid()
    {
        SetTranslateValid(false);
        SetRotateValid(false);
        SetScaleValid(false);
    }

private:
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

// src: PDB 1.10.155 (members, assignment, X / Y / Z / W, Set and their parameters)
class NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    const NiPoint4& operator=(const NiPoint4& arRhs)
    {
        Set(arRhs.X(), arRhs.Y(), arRhs.Z(), arRhs.W());
        return *this;
    }

    float X() const { return v.x; }
    float Y() const { return v.y; }
    float Z() const { return v.z; }
    float W() const { return v.w; }

    void Set(float fX, float fY, float fZ, float fW)
    {
        m_pt[0] = fX;
        m_pt[1] = fY;
        m_pt[2] = fZ;
        m_pt[3] = fW;
    }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (member)
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

// NiMatrix3::IDENTITY (src: PDB 1.10.155), a static member the shared map does not name
extern const NiMatrix3 DAT_143848810;

// src: PDB 1.10.155 (the nested AccumArrayItem: members, ClearValues)
class NiBlendAccumTransformInterpolator
{
public:
    class AccumArrayItem
    {
    public:
        void ClearValues();

    private:
        float m_fLastTime;
        NiQuatTransform m_kLastValue;
        NiQuatTransform m_kDeltaValue;
        uint8_t unknown044[0xC];
        NiMatrix3 m_kRefFrame;
    };
};

// Forgets what was accumulated: no last time, the last and delta transforms invalid, the identity as reference frame.
void NiBlendAccumTransformInterpolator::AccumArrayItem::ClearValues()
{
    m_fLastTime = -FLT_MAX;
    m_kLastValue.MakeInvalid();
    m_kDeltaValue.MakeInvalid();
    m_kRefFrame = DAT_143848810;
}
}   // namespace f4m_141c26b80

// @f4 0x141c26c50
namespace f4m_141c26c50 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a9e0;

class NiBlendAccumTransformInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendAccumTransformInterpolator::GetRTTI() const
{
    return &DAT_145c0a9e0;
}
}   // namespace f4m_141c26c50

// @f4 0x141c26c60
namespace f4m_141c26c60 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a960;

class NiTransformController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTransformController::GetRTTI() const
{
    return &DAT_145c0a960;
}
}   // namespace f4m_141c26c60

// @f4 0x141c26c70
namespace f4m_141c26c70 {
extern "C" void FUN_141c2f480(void* self, void* a, int32_t b, int32_t c);

// A four-word vector stored at 0x24 and a target pointer at 0x38.  src: reasoned name
struct Target {
    uint8_t pad000[0x24];
    uint32_t x;      // 0x24
    uint32_t y;      // 0x28
    uint32_t z;      // 0x2c
    uint32_t w;      // 0x30
    uint32_t pad34;  // 0x34
    void* target;    // 0x38
};

// Copies the four words and refreshes the target when one is set.  src: reasoned name
void FUN_141c26c70(Target* self, const uint32_t* words)
{
    self->x = words[0];
    self->y = words[1];
    self->z = words[2];
    self->w = words[3];

    if (self->target != NULL)
        FUN_141c2f480(self->target, NULL, 0, 0);
}
}   // namespace f4m_141c26c70

// @f4 0x141c26ca0
namespace f4m_141c26ca0 {
uint64_t FUN_141c2f640(uint64_t, uint32_t, uint32_t, uint32_t);

void FUN_141c26ca0(uint64_t arg1, float arg2)
{
    *reinterpret_cast<float*>(arg1 + 0x34) = arg2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (value2 == 0) {
        return;
    }
    FUN_141c2f640(value2, 0, 0, 0);
    return;
}
}   // namespace f4m_141c26ca0

// @f4 0x141c26cc0
namespace f4m_141c26cc0 {
uint64_t FUN_141c2f560(uint64_t, uint32_t, uint32_t, uint32_t);

uint64_t FUN_141c26cc0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (value7 == 0) {
        return static_cast<uint64_t>(value5);
    }
    return FUN_141c2f560(value7, 0, 0, 0);
}
}   // namespace f4m_141c26cc0

// @f4 0x141c26db0
namespace f4m_141c26db0 {
void FUN_141c2bd50();

void FUN_141c26db0(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c26db0

// @f4 0x141c26dc0
namespace f4m_141c26dc0 {
void FUN_141c2bd80();

void FUN_141c26dc0(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c26dc0

// @f4 0x141c26dd0
namespace f4m_141c26dd0 {
void FUN_141c2bd70();

void FUN_141c26dd0(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c26dd0

// @f4 0x141c26de0
namespace f4m_141c26de0 {
void FUN_141c2bd60();

void FUN_141c26de0(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c26de0

// @f4 0x141c26df0
namespace f4m_141c26df0 {
void FUN_141c2bd40();

void FUN_141c26df0(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c26df0

// @f4 0x141c26e00
namespace f4m_141c26e00 {
void* FUN_141b3d6c0(size_t bytes);      // NiAlloc

namespace BSAnimNoteListener
{
    struct BSAnimReceiverType;
}

// src: RTTI (vtable ??_7?$NiTMallocInterface@...)
template <class T>
class NiTMallocInterface
{
};

// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray() throw()
    {
        maxSize = 0;
        base = 0;
        size = 0;
        growBy = 1;
        usedSize = 0;
    }
    virtual ~NiTArray() {}

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray() throw()
        : NiTArray<T, NiTMallocInterface<T> >()
    {
    }
    virtual ~NiTPrimitiveArray() {}
};

typedef NiTPrimitiveArray<BSAnimNoteListener::BSAnimReceiverType*> Array_141c26e00;

Array_141c26e00* FUN_141c26e00(Array_141c26e00* self)
{
    self->Array_141c26e00::NiTPrimitiveArray();
    return self;
}
}   // namespace f4m_141c26e00

// @f4 0x141c26e30
namespace f4m_141c26e30 {
extern unsigned char DAT_142e1ee38[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);
void FUN_141b3d920(__int64);

void FUN_141c26e30(__int64 obj)
{
    unsigned int value;
    __int64 count;
    unsigned int value2;
    __int64 value3;
    __int64 value4;
    __int64 ptr;
    __int64 value5;
    value = *(unsigned short*)((char*)obj + 0x12);
    if (value != 0) {
        count = value;
        do {
            value2 = *(unsigned short*)((char*)obj + 0x12);
            if ((unsigned short)value2 == 0) {
                value3 = 0;
                goto done;
            }
            value4 = (unsigned int)(unsigned short)((unsigned short)value2 - 1);
            ptr = *(__int64*)((char*)obj + 8);
            *(unsigned short*)((char*)obj + 0x12) = (unsigned short)value4;
            value3 = *(__int64*)((char*)ptr + value4 * 8);
            *(__int64*)((char*)ptr + value4 * 8) = 0;
            if (value3 != 0) {
                *(unsigned short*)((char*)obj + 0x14) += (unsigned short)65535;
            }
            done:
            if (*(int*)DAT_1438cce00 != 2) {
                FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
            }
            FUN_141b0f2e0((__int64)DAT_1438cc980, value3, 0);
            --count;
        } while (count != 0);
    }
    value5 = *(__int64*)((char*)obj + 8);
    *(__int64*)obj = (__int64)DAT_142e1ee38;
    FUN_141b3d920(value5);
}
}   // namespace f4m_141c26e30

// @f4 0x141c26f00
namespace f4m_141c26f00 {
class BSAnimNoteListener;

class IBSAnimNoteReceiver
{
public:
    virtual ~IBSAnimNoteReceiver();
};

namespace BSAnimNote
{
enum AnimNoteType
{
    kAnimNoteType_None = 0
};
}

class MemoryManager
{
    friend class BSAnimNoteListener;

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);

public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abClear);
};

extern "C"
{
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
}

template <class T>
class NiTMallocInterface
{
};

template <class T, class Alloc>
class NiTArray
{
public:
    void SetSize(unsigned int auiNewSize);

    void* m_pkAllocator;
    T* m_pBase;
    unsigned short usSize;
    unsigned short usUsed;
    unsigned short usActive;
    unsigned short usGrowBy;
};

class BSAnimNoteListener
{
public:
    struct BSAnimReceiverType
    {
        BSAnimNote::AnimNoteType eType;
        IBSAnimNoteReceiver* pkReceiver;
    };

    NiTArray<BSAnimReceiverType*, NiTMallocInterface<BSAnimReceiverType*> > ReceiverA;

    bool Register(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver* apReceiver);
};

bool BSAnimNoteListener::Register(BSAnimNote::AnimNoteType aeType, IBSAnimNoteReceiver* apReceiver) // src: PC_PDB_2019 0x141c26f00
{
    int iFound = -1;
    unsigned int uiIndex = 0;
    unsigned int uiUsed = ReceiverA.usUsed;

    if (uiUsed)
    {
        BSAnimReceiverType** ppkReceiver = ReceiverA.m_pBase;
        for (; uiIndex < uiUsed; ++uiIndex)
        {
            BSAnimReceiverType* pkReceiver = *ppkReceiver;
            if (pkReceiver->eType == aeType && pkReceiver->pkReceiver == apReceiver)
                iFound = (int)uiIndex;
            ++ppkReceiver;
        }
        if (iFound != -1)
            return false;
    }

    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);

    BSAnimReceiverType* pkNew = (BSAnimReceiverType*)DAT_1438cc980.Allocate(sizeof(BSAnimReceiverType), 0, false);
    if (pkNew)
    {
        pkNew->eType = aeType;
        pkNew->pkReceiver = apReceiver;
    }
    else
        pkNew = nullptr;

    unsigned int uiOld = ReceiverA.usUsed;
    if (uiOld >= (unsigned int)ReceiverA.usSize)
        ReceiverA.SetSize(uiOld + ReceiverA.usGrowBy);

    unsigned int uiNewUsed = ReceiverA.usUsed;
    if (uiOld >= uiNewUsed)
    {
        ReceiverA.usUsed = (unsigned short)(uiOld + 1);
        if (pkNew)
            ++ReceiverA.usActive;
    }
    else
    {
        if (pkNew)
        {
            if (ReceiverA.m_pBase[uiOld] == nullptr)
                ++ReceiverA.usActive;
        }
        else if (ReceiverA.m_pBase[uiOld] != nullptr)
            --ReceiverA.usActive;
    }

    ReceiverA.m_pBase[uiOld] = pkNew;
    return false;
}
}   // namespace f4m_141c26f00
