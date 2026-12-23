// src/f4staging/f4blk_141c40000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <math.h>
#include "MemoryManager.h"

// @f4 0x141c4a170
namespace f4m_141c4a170 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};
extern void* DAT_142e24aa8[];
void FUN_141c2cc50(Object* apThis);

Object* FUN_141c4a170(Object* apThis)
{
	FUN_141c2cc50(apThis);
	apThis->pVtable = DAT_142e24aa8;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_141c4a170

// @f4 0x141c4a1b0
namespace f4m_141c4a1b0 {
extern uint8_t DAT_142e24aa8[];
void FUN_141c2cc50();

uint64_t *
FUN_141c4a1b0(uint64_t *argument1,uint32_t argument2,uint64_t argument3,int64_t argument4)

{
  FUN_141c2cc50();
  *argument1 = (uint64_t)DAT_142e24aa8;
  argument1[3] = argument3;
  *(uint64_t *)((int64_t)argument1 + 0x24) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x2c) = 0;
  *(uint32_t *)(argument1 + 4) = argument2;
  argument1[6] = argument4;
  if (argument4 != 0) {
        _InterlockedIncrement((long *)((int *)(argument4 + 8)));
  }
  return argument1;
}
}   // namespace f4m_141c4a1b0

// @f4 0x141c4a220
namespace f4m_141c4a220 {
extern char DAT_1438cc980;      // the memory manager
extern unsigned int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(char* manager, unsigned int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned) throw();
};

class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* pData;
};

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;         // 0x08
};

template <class T>
class NiPointer
{
public:
    ~NiPointer() throw()
    {
        T* p = m_pObject;
        if (p && AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
    T* m_pObject;
};

class NiFloatData : public NiRefObject {};

class NiObject
{
public:
    virtual ~NiObject();
    volatile long m_uiRefCount;         // 0x08
};

class NiInterpolator : public NiObject
{
public:
    float m_fLastTime;                  // 0x10
};

class NiKeyBasedInterpolator : public NiInterpolator
{
public:
    virtual ~NiKeyBasedInterpolator();
};

// src: RTTI
class BSTreadTransfInterpolator : public NiKeyBasedInterpolator
{
public:
    struct LinkInfo
    {
        char pad[0x40];
        BSFixedString name;             // 0x40
    };

    virtual ~BSTreadTransfInterpolator();

    LinkInfo* Links;                    // 0x18
    unsigned int uiNumLinks;            // 0x20
    float fCurrLerp;                    // 0x24
    float fDiffLerp;                    // 0x28
    unsigned int uiLastLerpIdx;         // 0x2c
    NiPointer<NiFloatData> spLerpData;  // 0x30
};

// src: PC_PDB_2019 0x141c4a220
BSTreadTransfInterpolator::~BSTreadTransfInterpolator()
{
    if (Links)
    {
        void* block = (char*)Links - 8;
        int count = *(int*)block;
        LinkInfo* link = Links + count;
        while (--count >= 0)
        {
            --link;
            link->name.~BSFixedString();
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Deallocate(block, false);
    }
}
}   // namespace f4m_141c4a220

// @f4 0x141c4a2e0
namespace f4m_141c4a2e0 {
class BSTreadTransfInterpolator;

unsigned int FUN_141c4a2e0(const BSTreadTransfInterpolator*)
{
    return 0x1u;
}
}   // namespace f4m_141c4a2e0

// @f4 0x141c4a2f0
namespace f4m_141c4a2f0 {
// Returns the count held by the +0x30 object for index 0; any other index, or no object, gives 0.
// src: reasoned name unknown; kept as the placeholder.

struct Data141c4a2f0 {
    uint8_t unk00[0x10];
    uint32_t count;
};

struct Object141c4a2f0 {
    uint8_t unk00[0x30];
    Data141c4a2f0* data;

    uint32_t FUN_141c4a2f0(uint16_t index);
};

uint32_t Object141c4a2f0::FUN_141c4a2f0(uint16_t index)
{
    if (index == 0 && data)
        return data->count;
    return 0;
}
}   // namespace f4m_141c4a2f0

// @f4 0x141c4a310
namespace f4m_141c4a310 {
// The key type of a channel: the data's for channel 0, the only one; 0 otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (BSTreadTransfInterpolator); its data field as the NIF format names it (src: nif.xml (NifTools), Data).
class BSTreadTransfInterpolator : public NiObject
{
public:
    uint32_t FUN_141c4a310(uint16_t channel) const;

    unsigned char unknown010[0x20];
    NiFloatData* data;   // 030
};

uint32_t BSTreadTransfInterpolator::FUN_141c4a310(uint16_t channel) const
{
    if (channel == 0 && data)
        return data->data.interpolation;
    return 0;
}
}   // namespace f4m_141c4a310

// @f4 0x141c4a330
namespace f4m_141c4a330 {
// The kind of key content of a channel: 0 for channel 0, the only one; 6 for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (BSTreadTransfInterpolator); its data field as the NIF format names it (src: nif.xml (NifTools), Data).
class BSTreadTransfInterpolator : public NiObject
{
public:
    uint32_t FUN_141c4a330(uint16_t channel) const;

};

uint32_t BSTreadTransfInterpolator::FUN_141c4a330(uint16_t channel) const
{
    return channel == 0 ? 0 : 6;
}
}   // namespace f4m_141c4a330

// @f4 0x141c4a340
namespace f4m_141c4a340 {
// The key array of a channel: the data's for channel 0, the only one; null otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (BSTreadTransfInterpolator); its data field as the NIF format names it (src: nif.xml (NifTools), Data).
class BSTreadTransfInterpolator : public NiObject
{
public:
    void* FUN_141c4a340(uint16_t channel) const;

    unsigned char unknown010[0x20];
    NiFloatData* data;   // 030
};

void* BSTreadTransfInterpolator::FUN_141c4a340(uint16_t channel) const
{
    if (channel == 0 && data)
        return data->data.keys;
    return NULL;
}
}   // namespace f4m_141c4a340

// @f4 0x141c4a360
namespace f4m_141c4a360 {
// The size of one key of a channel: the data's for channel 0, the only one; 0 otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (BSTreadTransfInterpolator); its data field as the NIF format names it (src: nif.xml (NifTools), Data).
class BSTreadTransfInterpolator : public NiObject
{
public:
    uint8_t FUN_141c4a360(uint16_t channel) const;

    unsigned char unknown010[0x20];
    NiFloatData* data;   // 030
};

uint8_t BSTreadTransfInterpolator::FUN_141c4a360(uint16_t channel) const
{
    if (channel == 0 && data)
        return data->data.keySize;
    return 0;
}
}   // namespace f4m_141c4a360

// @f4 0x141c4a380
namespace f4m_141c4a380 {
class Object;

class Object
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
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	char pad08[0x28];
	unsigned __int64 u30;
};



unsigned char FUN_141c4a380(Object* apThis)
{
	if (apThis->u30)
	{
	apThis->V61();
	}
	return 0;
}
}   // namespace f4m_141c4a380

// @f4 0x141c4a460
namespace f4m_141c4a460 {
class BSTreadTransfInterpolator;

bool FUN_141c4a460(const BSTreadTransfInterpolator*)
{
    return true;
}
}   // namespace f4m_141c4a460

// @f4 0x141c4a470
namespace f4m_141c4a470 {
void FUN_141c49d90();

void FUN_141c4a470(void)
{
    FUN_141c49d90();
    return;
}
}   // namespace f4m_141c4a470

// @f4 0x141c4a480
namespace f4m_141c4a480 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_141c4a480(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_141c4a480

// @f4 0x141c4a490
namespace f4m_141c4a490 {
// src: PC_PDB_2019 0x141c4a490 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern float DAT_142e1ce4c;
extern float DAT_14384a538;
extern float DAT_14384a53c;
extern float DAT_14384a540;
extern uint32_t DAT_145c0a848;
extern uint32_t DAT_145c0a84c;
extern uint32_t DAT_145c0a850;
extern uint32_t DAT_145c0a854;

void* FUN_141b41ca0(void* self);

namespace BSTreadTransfInterpolator {
class LinkInfo
{
public:
    LinkInfo();

    struct { float unk00; float unk04; float unk08; uint32_t unk0C; uint32_t unk10; uint32_t unk14; uint32_t unk18; float unk1C; } Start;   // 00 NiQuatTransform
    struct { float unk00; float unk04; float unk08; uint32_t unk0C; uint32_t unk10; uint32_t unk14; uint32_t unk18; float unk1C; } End;   // 20 NiQuatTransform
    uint8_t Name[0x8];   // 40 BSFixedString
};
}


BSTreadTransfInterpolator::LinkInfo::LinkInfo()
{
    Start.unk00 = DAT_14384a538;
    Start.unk04 = DAT_14384a53c;
    Start.unk08 = DAT_14384a540;
    Start.unk0C = DAT_145c0a848;
    Start.unk10 = DAT_145c0a84c;
    Start.unk14 = DAT_145c0a850;
    Start.unk18 = DAT_145c0a854;
    Start.unk1C = DAT_142e1ce4c;
    End.unk00 = DAT_14384a538;
    End.unk04 = DAT_14384a53c;
    End.unk08 = DAT_14384a540;
    End.unk0C = DAT_145c0a848;
    End.unk10 = DAT_145c0a84c;
    End.unk14 = DAT_145c0a850;
    End.unk18 = DAT_145c0a854;
    End.unk1C = DAT_142e1ce4c;
    FUN_141b41ca0(&Name);
}
}   // namespace f4m_141c4a490

// @f4 0x141c4a660
namespace f4m_141c4a660 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c4a220(void*, int);

void* FUN_141c4a660(void* apArg1, int apArg2)
{
    FUN_141c4a220(apArg1, apArg2);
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
}   // namespace f4m_141c4a660

// @f4 0x141c4a6c0
namespace f4m_141c4a6c0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bc08;

class BSTreadTransfInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTreadTransfInterpolator::GetRTTI() const
{
    return &DAT_145c0bc08;
}
}   // namespace f4m_141c4a6c0

// @f4 0x141c4a6d0
namespace f4m_141c4a6d0 {
void FUN_141c2bd50();

void FUN_141c4a6d0(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c4a6d0

// @f4 0x141c4a6e0
namespace f4m_141c4a6e0 {
void FUN_141c2bd80();

void FUN_141c4a6e0(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c4a6e0

// @f4 0x141c4a6f0
namespace f4m_141c4a6f0 {
void FUN_141c2bd70();

void FUN_141c4a6f0(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c4a6f0

// @f4 0x141c4a700
namespace f4m_141c4a700 {
void FUN_141c2bd60();

void FUN_141c4a700(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c4a700

// @f4 0x141c4a710
namespace f4m_141c4a710 {
void FUN_141c2bd40();

void FUN_141c4a710(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c4a710

// @f4 0x141c4a720
namespace f4m_141c4a720 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e24cf8[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void FUN_141c565e0(void* mem);
void FUN_141c56410(void* self, void* prop, void* arg);
}

struct _141c4a720_Tls {
    uint32_t prev;
    _141c4a720_Tls(uint32_t v) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = v;
    }
    ~_141c4a720_Tls() {
        DAT_146a8c9c0 = prev;
    }
};

struct _141c4a720_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c4a720(void* self, void* arg) {
    _141c4a720_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c4a720_Obj* obj = (_141c4a720_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x50, 0, false);
    if (obj) {
        FUN_141c565e0(obj);
        obj->vtbl = DAT_142e24cf8;
    } else {
        obj = 0;
    }
    FUN_141c56410(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c4a720

// @f4 0x141c4a800
namespace f4m_141c4a800 {
// src: PC_PDB_2019 0x141c4a800
class NiStream;

class NiFloatInterpController
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

class BSFrustumFOVController : public NiFloatInterpController
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

extern "C" bool FUN_141c56420(NiFloatInterpController* controller, NiStream& kStream);

// src: PC_PDB_2019 0x141c4a800
bool BSFrustumFOVController::RegisterStreamables(NiStream& kStream)
{
    return FUN_141c56420(this, kStream);
}
}   // namespace f4m_141c4a800

// @f4 0x141c4a810
namespace f4m_141c4a810 {
void FUN_141c56430();

void FUN_141c4a810(void)
{
    FUN_141c56430();
    return;
}
}   // namespace f4m_141c4a810

// @f4 0x141c4a820
namespace f4m_141c4a820 {
void FUN_141c56440();

void FUN_141c4a820(void)
{
    FUN_141c56440();
    return;
}
}   // namespace f4m_141c4a820

// @f4 0x141c4a830
namespace f4m_141c4a830 {
void FUN_141c56450();

void FUN_141c4a830(void)
{
    FUN_141c56450();
    return;
}
}   // namespace f4m_141c4a830

// @f4 0x141c4a840
namespace f4m_141c4a840 {
void FUN_141c56460();

void FUN_141c4a840(void)
{
    FUN_141c56460();
    return;
}
}   // namespace f4m_141c4a840

// @f4 0x141c4a850
namespace f4m_141c4a850 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e24cf8[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141c565e0(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoTag_141c4a850 {
    uint32_t prev;
    AutoTag_141c4a850(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_141c4a850() {
        DAT_146a8c9c0 = prev;
    }
};

struct CreatedObj_141c4a850 {
    void* vtbl;
};

static inline void* GetMemMgr_141c4a850() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a BSFrustumFOVController instance under TLS tag 0x74.
// src: reasoned name
void* Create_BSFrustumFOVController_141c4a850()
{
    AutoTag_141c4a850 guard(0x74);
    CreatedObj_141c4a850* obj = (CreatedObj_141c4a850*)FUN_141b0efd0(GetMemMgr_141c4a850(), 0x50, 0, false);
    if (obj) {
        FUN_141c565e0(obj);
        obj->vtbl = DAT_142e24cf8;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c4a850

// @f4 0x141c4a900
namespace f4m_141c4a900 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e24cf8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c4a900();
};
// Base class constructor.
void FUN_141c565e0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c4a900()
{
    FUN_141c565e0(this);
    vftable = DAT_142e24cf8;
    return this;
}
}   // namespace f4m_141c4a900

// @f4 0x141c4a930
namespace f4m_141c4a930 {
extern const float DAT_142e1cc08;

class NiFrustum {
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
};
class NiCamera {
public:
    char sceneObjectAndWorldToCam[0x160];
    NiFrustum m_kViewFrustum;
};
class NiInterpolator;
struct InterpolatorMethods {
    void* objectAndInterpolation[44];
    bool (*UpdateFloat)(NiInterpolator*, float, NiCamera*, float&);
    void* channelOperations[12];
    bool (*AlwaysUpdate)(NiInterpolator*);
};
class NiInterpolator {
public:
    InterpolatorMethods* methods;
};
class NiTimeController {
public:
    virtual ~NiTimeController();
    unsigned refCount, objectFlags;
    unsigned short m_uFlags;
    float m_fFrequency, m_fPhase, m_fLoKeyTime, m_fHiKeyTime;
    float m_fStartTime, m_fLastTime, m_fWeightedLastTime, m_fScaledTime;
    NiCamera* m_pkTarget;
    NiTimeController* m_spNext;
};
class NiUpdateData { public: float fTime; };
class BSFrustumFOVController : public NiTimeController {
    NiInterpolator* m_spInterpolator;
public:
    virtual void Update(NiUpdateData& UpdateData);
};
extern bool FUN_141c25c70(NiTimeController *self, float fTime);
extern void FUN_141bac520(NiCamera *self, NiFrustum const& kFrustum);

// src: PC_PDB_2019 0x141c4a930
void BSFrustumFOVController::Update(NiUpdateData& UpdateData)
{
    if (static_cast<unsigned char>(m_uFlags >> 5) & 1)
        m_fScaledTime = DAT_142e1cc08;
    else if (FUN_141c25c70(this, UpdateData.fTime) &&
             (!m_spInterpolator || !m_spInterpolator->methods->AlwaysUpdate(m_spInterpolator)))
        return;

    float ftanFOV;
    if (m_spInterpolator && m_spInterpolator->methods->UpdateFloat(
            m_spInterpolator, m_fScaledTime, m_pkTarget, ftanFOV)) {
        NiCamera* camera = m_pkTarget;
        NiFrustum newFrustum = camera->m_kViewFrustum;
        newFrustum.m_fLeft = -ftanFOV;
        newFrustum.m_fRight = ftanFOV;
        newFrustum.m_fTop = ftanFOV * 0.75f;
        newFrustum.m_fBottom = ftanFOV * -0.75f;
        FUN_141bac520(camera, newFrustum);
    }
}
}   // namespace f4m_141c4a930

// @f4 0x141c4aa70
namespace f4m_141c4aa70 {
// addr: 0x141c4aa70
// src: reasoned from disassembly - RTTI base-class chain membership test

struct Rtti141c4aa70 {
    void* name;
    Rtti141c4aa70* base;
};

struct Obj141c4aa70 {
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual Rtti141c4aa70* rtti() = 0;
};

extern Rtti141c4aa70 DAT_145c0a0c8;

bool FUN_141c4aa70(void* a1, Obj141c4aa70* obj)
{
    if (!obj)
        return false;
    Rtti141c4aa70* t = obj->rtti();
    while (t) {
        if (t == &DAT_145c0a0c8)
            return true;
        t = t->base;
    }
    return false;
}
}   // namespace f4m_141c4aa70

// @f4 0x141c4aac0
namespace f4m_141c4aac0 {
// The camera object holding the field of view.  src: reasoned name
struct Camera {
    uint8_t m_pad000[0x164];
    float m_fField164;   // +0x164
};

// The controller that owns the camera.  src: RTTI (BSFrustumFOVController)
struct BSFrustumFOVController {
    uint8_t m_pad00[0x38];
    Camera* m_pField38;  // +0x38
};

// The angle scale.  src: data in the executable
extern "C" float DAT_142c49180;

// Writes the controller's vertical half-angle.  src: RTTI (BSFrustumFOVController,
// virtual function slot 64)
void FUN_141c4aac0(BSFrustumFOVController* self, float* pResult)
{
    Camera* pCamera = self->m_pField38;
    *pResult = atanf(pCamera->m_fField164) * DAT_142c49180;
}
}   // namespace f4m_141c4aac0

// @f4 0x141c4ab00
namespace f4m_141c4ab00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c4a850();

void FUN_141c4ab00(void)
{
    FUN_141c4a850();
    return;
}
}   // namespace f4m_141c4ab00

// @f4 0x141c4ab10
namespace f4m_141c4ab10 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141ba6950(void* apThis);

void FUN_141c4ab10(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x48);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	FUN_141ba6950(apThis);
}
}   // namespace f4m_141c4ab10

// @f4 0x141c4ab40
namespace f4m_141c4ab40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiInterpController;

void FUN_141ba6950(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class BSFrustumFOVControllerMemberRef {
public:
    virtual ~BSFrustumFOVControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVBSFrustumFOVController@@); the reference it holds at +0x48
struct BSFrustumFOVControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    BSFrustumFOVControllerMemberRef* member;  // 48
};

// src: RTTI (slot 0 of BSFrustumFOVController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSFrustumFOVControllerDtorView* object, unsigned int flags)
{
    BSFrustumFOVControllerMemberRef* member = object->member;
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
}   // namespace f4m_141c4ab40

// @f4 0x141c4abb0
namespace f4m_141c4abb0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bc20;

class BSFrustumFOVController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFrustumFOVController::GetRTTI() const
{
    return &DAT_145c0bc20;
}
}   // namespace f4m_141c4abb0

// @f4 0x141c4abc0
namespace f4m_141c4abc0 {
extern uint8_t DAT_145c0bc35;
extern uint8_t DAT_145c0b7e2;

typedef void (*Fn)();
void FUN_141c4ad00();
void FUN_141c4aea0();
void FUN_141c4afd0();
void FUN_141c4b070();
void FUN_141c4b3b0();
void FUN_141c4b3f0();
void FUN_141c4b0d0();
extern char DAT_141c4afb0[];
extern char DAT_141c4b450[];

extern Fn DAT_145c0aa70;
extern Fn DAT_145c0b5b0;
extern void* DAT_145c0ab90;
extern void* DAT_145c0b130;
extern void* DAT_145c0add0;
extern Fn DAT_145c0b250;
extern void* DAT_145c0aef0;
extern Fn DAT_145c0b370;
extern Fn DAT_145c0acb0;
extern Fn DAT_145c0b010;
extern void* DAT_145c0b6d0;
extern Fn DAT_145c0b490;

int FUN_141c4abc0()
{
    if (DAT_145c0bc35)
        return 0;
    DAT_145c0bc35 = 1;
    DAT_145c0aa70 = FUN_141c4ad00;
    DAT_145c0b7e2 = 0x10;
    DAT_145c0b5b0 = FUN_141c4aea0;
    DAT_145c0ab90 = 0;
    DAT_145c0b130 = DAT_141c4afb0;
    DAT_145c0add0 = 0;
    DAT_145c0b250 = FUN_141c4afd0;
    DAT_145c0aef0 = 0;
    DAT_145c0b370 = FUN_141c4b070;
    DAT_145c0acb0 = FUN_141c4b3b0;
    DAT_145c0b010 = FUN_141c4b3f0;
    DAT_145c0b6d0 = DAT_141c4b450;
    DAT_145c0b490 = FUN_141c4b0d0;
    return 1;
}
}   // namespace f4m_141c4abc0

// @f4 0x141c4ac80
namespace f4m_141c4ac80 {
// Fills one slot of the per-category callback tables with this module's handlers.
typedef void (*SlotCallback)();

void FUN_141c4b3b0();
void FUN_141c4b3f0();
void FUN_141c4b0d0();
extern char DAT_141c4b450[];

extern SlotCallback DAT_145c0aca0[][6];
extern void* DAT_145c0ab80[][6];
extern SlotCallback DAT_145c0b000[][6];
extern void* DAT_145c0adc0[][6];
extern void* DAT_145c0b6c0[][6];
extern void* DAT_145c0aee0[][6];
extern SlotCallback DAT_145c0b480[][6];

void FUN_141c4ac80(int category, int slot)
{
    DAT_145c0aca0[category][slot] = FUN_141c4b3b0;
    DAT_145c0ab80[category][slot] = 0;
    DAT_145c0b000[category][slot] = FUN_141c4b3f0;
    DAT_145c0adc0[category][slot] = 0;
    DAT_145c0b6c0[category][slot] = DAT_141c4b450;
    DAT_145c0aee0[category][slot] = 0;
    DAT_145c0b480[category][slot] = FUN_141c4b0d0;
}
}   // namespace f4m_141c4ac80

// @f4 0x141c4ae30
namespace f4m_141c4ae30 {
uint64_t FUN_141c2d0b0();
class DispatchInterface141c4ae30_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c4ae30_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c4ae30(uint64_t arg1, uint64_t arg2)
{
    FUN_141c2d0b0();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c4ae30_31*>(value2)->Invoke(arg1 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c4ae30_4f*>(value6)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141c4ae30

// @f4 0x141c4aea0
namespace f4m_141c4aea0 {
class Stream_141c4aea0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual uint64_t unk30(void* destination, uint32_t size);

    uint64_t position;
};

struct Loader_141c4aea0 {
    uint8_t field00[0x3a0];
    Stream_141c4aea0* stream;
};

struct Record_141c4aea0 {
    uint8_t field00[0x8];
    uint32_t first;
    uint32_t second;
};

void FUN_141c2d110(Loader_141c4aea0* loader, Record_141c4aea0* record);

void FUN_141c4aea0(Loader_141c4aea0* loader, Record_141c4aea0* records, uint32_t count)
{
    for (uint32_t i = 0; i < count; i++)
    {
        Record_141c4aea0* record = &records[i];
        FUN_141c2d110(loader, record);
        Stream_141c4aea0* stream = loader->stream;
        stream->position += stream->unk30(&record->first, 4);
        stream = loader->stream;
        stream->position += stream->unk30(&record->second, 4);
    }
}
}   // namespace f4m_141c4aea0

// @f4 0x141c4af40
namespace f4m_141c4af40 {
uint64_t FUN_141c2d110();
class DispatchInterface141c4af40_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c4af40_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c4af40(uint64_t arg1, uint64_t arg2)
{
    FUN_141c2d110();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c4af40_31*>(value2)->Invoke(arg2 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c4af40_4f*>(value6)->Invoke(arg2 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141c4af40

// @f4 0x141c4afb0
namespace f4m_141c4afb0 {
// Same code as 0x141d28110 (matched). Original name unknown.

struct FourU32 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

void FUN_141c4afb0(FourU32* dst, const FourU32* src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}
}   // namespace f4m_141c4afb0
