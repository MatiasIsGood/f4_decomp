// src/f4staging/f4blk_140340000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140349070
namespace f4m_140349070 {
class Object;
class Type1_88;
class Type2_90;

struct Memberb0_Object
{
	char data[0x8];
};

struct Memberb8_Object
{
	char data[0x8];
};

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
	char pad08[0x80];
	Type1_88* p88;
	Type2_90* p90;
	unsigned __int64 u98;
	char pada0[0x10];
	Memberb0_Object kb0;
	Memberb8_Object kb8;
};

class Type1_88
{

public:
	virtual void V0(unsigned int);
	char pad08[0x8];
	unsigned int u10;
};

class Type2_90
{

public:
	virtual void V0(unsigned int);
	char pad08[0x8];
	unsigned int u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_140155450(void*);

void FUN_140349070(Object* apThis)
{
	unsigned __int64 v0 = apThis->u98;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u98 = 0;
	apThis->V2();
	apThis->V8();
	apThis->V5();
	Type1_88* v1 = apThis->p88;
	if (v1)
	{
	if (((unsigned char)(v1->u10 >> 0xe) & 1))
	{
	v1->V0(1);
	apThis->p88 = 0;
	}
	}
	Type2_90* v2 = apThis->p90;
	if (v2)
	{
	if (((unsigned char)(v2->u10 >> 0xe) & 1))
	{
	v2->V0(1);
	apThis->p90 = 0;
	}
	}
	FUN_140155450(&apThis->kb0);
	FUN_140155450(&apThis->kb8);
}
}   // namespace f4m_140349070

// @f4 0x1403492e0
namespace f4m_1403492e0 {
class BGSKeywordForm;

class TESObjectWEAP
{
public:
    class InstanceData
    {
    public:
        virtual ~InstanceData();
        virtual BGSKeywordForm* GetKeywordData() const;

        char pad08[0x78];
        BGSKeywordForm* keywords;  // 0x80
    };
};

// src: modding community (TBO_InstanceData::GetKeywordData, vtable slot 1)
BGSKeywordForm* TESObjectWEAP::InstanceData::GetKeywordData() const
{
    return keywords;
}
}   // namespace f4m_1403492e0

// @f4 0x1403492f0
namespace f4m_1403492f0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	char pad08[0x78];
	unsigned __int64 u80;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_140140f00(unsigned __int64);

void FUN_1403492f0(Object* apThis)
{
	apThis->V2();
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x20, 0, false);
	if (r2)
	{
	unsigned __int64 r3 = FUN_140140f00(r2);
	apThis->u80 = r3;
	return;
	}
	apThis->u80 = 0;
}
}   // namespace f4m_1403492f0

// @f4 0x140349370
namespace f4m_140349370 {
// src: reasoned (an owned object with a deleting destructor in slot 0)
class Owned_140349370
{
public:
    virtual void DeleteThis(uint32_t free); // slot 0
};

// src: RTTI (TESObjectWEAP::InstanceData)
struct WeaponInstanceData_140349370
{
    void FUN_140349370();

    uint8_t          unk00[0x80];
    Owned_140349370* extra; // 0x80
};

// Virtual slot 2: deletes the extra data.
void WeaponInstanceData_140349370::FUN_140349370()
{
    if (extra)
        extra->DeleteThis(1);
    extra = NULL;
}
}   // namespace f4m_140349370

// @f4 0x1403493b0
namespace f4m_1403493b0 {
struct UnkObject {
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
    void* unk50;
};

void* FUN_1403493b0(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1403493b0

// @f4 0x1403493c0
namespace f4m_1403493c0 {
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
	char pad08[0x48];
	unsigned __int64 u50;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_140138df0(unsigned __int64);

void FUN_1403493c0(Object* apThis)
{
	apThis->V5();
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x18, 0, false);
	if (r2)
	{
	unsigned __int64 r3 = FUN_140138df0(r2);
	apThis->u50 = r3;
	return;
	}
	apThis->u50 = 0;
}
}   // namespace f4m_1403493c0

// @f4 0x140349430
namespace f4m_140349430 {
struct RefObject_140349430 {
    virtual void unk00(int flags) = 0;
};

struct Owner_140349430 {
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
    RefObject_140349430* ref;
};

void FUN_140349430(Owner_140349430* owner) {
    if (owner->ref != 0)
        owner->ref->unk00(1);
    owner->ref = 0;
}
}   // namespace f4m_140349430

// @f4 0x140349460
namespace f4m_140349460 {
struct Obj {
    char m_pad_0x0[0xa0];
    void* m_value;
};

void* FUN_140349460(Obj* self) { return self->m_value; }
}   // namespace f4m_140349460

// @f4 0x140349470
namespace f4m_140349470 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, bool a, bool b);
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_140349470 {
    uint8_t unk00[0xa0];
    void* unk_a0;
};

extern "C" void FUN_140349470(Cls_140349470* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*)>(vtbl[8])(self);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x18, false, false);
    if (mem != nullptr) {
        FUN_141b10fd0(mem);
        FUN_141b10d00(reinterpret_cast<uint8_t*>(mem) + 0x10);
        self->unk_a0 = mem;
    } else {
        self->unk_a0 = nullptr;
    }
}
}   // namespace f4m_140349470

// @f4 0x140349500
namespace f4m_140349500 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_140349500(int64_t argument1)

{
  int64_t *value1;
  
  value1 = *(int64_t **)(argument1 + 0xa0);
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      FUN_141b111f0((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    FUN_141b10fc0((uint64_t)(value1 + 2));
    FUN_141b11250((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    *(uint64_t *)(argument1 + 0xa0) = 0;
    return;
  }
  *(uint64_t *)(argument1 + 0xa0) = 0;
  return;
}
}   // namespace f4m_140349500

// @f4 0x1403495a0
namespace f4m_1403495a0 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void* FUN_1403495a0(Obj* self) { return self->m_value; }
}   // namespace f4m_1403495a0

// @f4 0x1403495b0
namespace f4m_1403495b0 {
// src: PDB 1.10.155
struct BGSMaterialSwap;
struct BGSBlockBashData;
struct BGSKeywordForm;
struct BGSSoundDescriptorForm;
struct BGSImpactDataSet;
struct TESLevItem;
struct TESAmmo;
struct BGSEquipSlot;
struct SpellItem;
struct BGSAimModel;
struct BGSZoomData;

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(void* buffer, unsigned* fence);                    // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* FUN_141b0efd0(void* buffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate  // src: PDB 1.10.155
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);                 // BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: PDB 1.10.155
void FUN_141b10d00(BSTArrayBase* arrayBase);                          // BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase {
};

// src: PDB 1.10.155
struct BSIntrusiveRefCounted {
    volatile uint32_t refCount;
};

// src: PDB 1.10.155
struct TBO_InstanceData : BSIntrusiveRefCounted {
    virtual ~TBO_InstanceData();
    virtual void* GetKeywordData() const;
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void* GetBlockBashData() const;
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual void* GetEnchantmentArray() const;
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual void* GetMaterialSwapArray() const;
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
};

// src: PDB 1.10.155
namespace TESObjectWEAP {
    struct InstanceData : TBO_InstanceData {
        BGSSoundDescriptorForm* pAttackSound;
        BGSSoundDescriptorForm* pAttackSound2D;
        BGSSoundDescriptorForm* pAttackLoop;
        BGSSoundDescriptorForm* pAttackFailSound;
        BGSSoundDescriptorForm* pIdleSound;
        BGSSoundDescriptorForm* pEquipSound;
        BGSSoundDescriptorForm* pUnEquipSound;
        BGSSoundDescriptorForm* pFastEquipSound;
        BGSBlockBashData* pBlockBashData;
        BGSImpactDataSet* pImpactDataSet;
        TESLevItem* pNPCAddAmmoList;
        TESAmmo* pAmmo;
        BGSEquipSlot* pEquipSlot;
        SpellItem* pEffect;
        BGSKeywordForm* pKeywords;
        BGSAimModel* pAimModel;
        BGSZoomData* pZoomData;
        void* pRangedData;
        void* pEnchantments;
        BSTArray<BGSMaterialSwap*>* pMaterialSwapA;

        // TESObjectWEAP::InstanceData::CreateMaterialSwapArray  // src: PDB 1.10.155
        virtual void CreateMaterialSwapArray();
    };
}

// TESObjectWEAP::InstanceData::CreateMaterialSwapArray  // src: PDB 1.10.155
void TESObjectWEAP::InstanceData::CreateMaterialSwapArray()
{
    DeleteMaterialSwapArray();
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    BSTArray<BGSMaterialSwap*>* array = (BSTArray<BGSMaterialSwap*>*)FUN_141b0efd0(DAT_1438cc980, 0x18, 0, false);
    if (array)
    {
        FUN_141b10fd0(array);
        FUN_141b10d00(array);
        pMaterialSwapA = array;
    }
    else
    {
        pMaterialSwapA = nullptr;
    }
}
}   // namespace f4m_1403495b0

// @f4 0x140349640
namespace f4m_140349640 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_140349640(int64_t argument1)

{
  int64_t *value1;
  
  value1 = *(int64_t **)(argument1 + 0xa8);
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      FUN_141b111f0((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    FUN_141b10fc0((uint64_t)(value1 + 2));
    FUN_141b11250((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    *(uint64_t *)(argument1 + 0xa8) = 0;
    return;
  }
  *(uint64_t *)(argument1 + 0xa8) = 0;
  return;
}
}   // namespace f4m_140349640

// @f4 0x1403496e0
namespace f4m_1403496e0 {
struct Obj {
    char m_pad_0x0[0xec];
    float m_value;
};

float FUN_1403496e0(Obj* self) { return self->m_value; }
}   // namespace f4m_1403496e0

// @f4 0x1403496f0
namespace f4m_1403496f0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    unsigned char pad108;
    unsigned char pad109;
    unsigned char pad10a;
    unsigned char pad10b;
    unsigned int unk10c;
};

unsigned int FUN_1403496f0(C* self)
{
    return self->unk10c;
}
}   // namespace f4m_1403496f0

// @f4 0x140349700
namespace f4m_140349700 {
float FUN_140349700(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x100);
}
}   // namespace f4m_140349700

// @f4 0x140349710
namespace f4m_140349710 {
// src: PC_PDB_2019 0x140349710
void FUN_14034e270(void* obj, void* data);
struct Globals { uint8_t pad[0x10]; volatile uint32_t flags; };
extern Globals* DAT_145aa4388;
struct InstanceData { void PostApplyMods(const void* apObj); };
void InstanceData::PostApplyMods(const void* apObj)
{
    auto f = DAT_145aa4388->flags;
    if ((((unsigned char)(f >> 3)) & 1) && apObj)
        FUN_14034e270((void*)apObj, this);
}
}   // namespace f4m_140349710

// @f4 0x140349740
namespace f4m_140349740 {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

extern char DAT_1458e3d70;

struct Node_140349740
{
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual Node_140349740* Get();      // slot 4, +0x20
	char pad08[0x108 - 8];
	uint64_t flags;                     // 0x108
};

struct Target_140349740
{
	virtual void v0();
	virtual void Destroy();             // +8
	volatile long refCount;             // 0x08 (shared with vptr slot; see below)
};

struct Obj_140349740
{
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual Node_140349740* Get();      // +0x20
};

struct Ref_140349740
{
	virtual void v0();
	virtual void Destroy();
	volatile long refCount;             // 0x08
	char pad0c[0x108 - 0xc];
	uint64_t flags;                     // 0x108
};

struct Visitor_140349740
{
	Ref_140349740** slot;
};

void FUN_140324280(void* self);
void FUN_140357bb0(void* node, Visitor_140349740* v);
void FUN_141d2c9c0(Ref_140349740* ref, bool a, int b, int c);

void FUN_140349740(void* self, Obj_140349740* obj, void* unused)
{
	FUN_140324280(self);
	if (obj)
	{
		Node_140349740* node = (Node_140349740*)obj->Get();
		if (node && DAT_1458e3d70)
		{
			if (node->Get())
			{
				Ref_140349740* ref = 0;
				Visitor_140349740 v;
				v.slot = &ref;
				FUN_140357bb0(node, &v);
				FUN_141d2c9c0(ref, true, 0, 0);
				ref->flags &= 0xffffffffbfffffffULL;
				Ref_140349740* p = ref;
				if (p && AtomicDecrement(&p->refCount) == 0)
					p->Destroy();
			}
		}
	}
}
}   // namespace f4m_140349740

// @f4 0x1403497f0
namespace f4m_1403497f0 {
// The file a record is loaded from; only its format version is used here.
struct SourceFile_1403497f0
{
    char pad000[0x2B0];
    unsigned short formatVersion;   // 0x2B0
};

// A form looked up by its identifier.
struct LinkedForm_1403497f0
{
    char pad00[0x14];
    unsigned int formID;            // 0x14
};

// The settings block filled from the record, field by field.
struct Settings_1403497f0
{
    char pad000[0x10];
    unsigned __int64 value10;       // 0x10
    unsigned __int64 value18;       // 0x18
    unsigned __int64 value20;       // 0x20
    unsigned __int64 value28;       // 0x28
    unsigned __int64 value30;       // 0x30
    unsigned __int64 value38;       // 0x38
    unsigned __int64 value40;       // 0x40
    unsigned __int64 value48;       // 0x48
    char pad050[0x68 - 0x50];
    unsigned __int64 value68;       // 0x68
    char pad070[0xC0 - 0x70];
    unsigned int unkC0;             // 0xC0
    unsigned int unkC4;             // 0xC4
    unsigned int unkC8;             // 0xC8
    unsigned int unkCC;             // 0xCC
    unsigned int unkD0;             // 0xD0
    unsigned int unkD4;             // 0xD4
    unsigned int unkD8;             // 0xD8
    unsigned int unkDC;             // 0xDC
    unsigned int unkE0;             // 0xE0
    unsigned int unkE4;             // 0xE4
    char padE8[0xEC - 0xE8];
    unsigned int unkEC;             // 0xEC
    char padF0[0xF4 - 0xF0];
    unsigned int unkF4;             // 0xF4
    unsigned int unkF8;             // 0xF8
    unsigned int unkFC;             // 0xFC
    char pad100[0x108 - 0x100];
    unsigned int unk108;            // 0x108
    unsigned int unk10C;            // 0x10C
    unsigned int flags110;          // 0x110
    unsigned int unk114;            // 0x114
    unsigned int unk118;            // 0x118
    char pad11C[0x120 - 0x11C];
    unsigned __int64 linkA;         // 0x120
    unsigned __int64 linkB;         // 0x128
    unsigned short unk130;          // 0x130
    unsigned short unk132;          // 0x132
    unsigned short unk134;          // 0x134
    unsigned char unk136;           // 0x136
    unsigned char unk137;           // 0x137
};

// A record's data and the read position in it.
struct RecordCursor_1403497f0
{
    char data[0x138];
    const char* position;       // 0x138
    unsigned short unk140;      // 0x140
};

bool FUN_1401317f0(SourceFile_1403497f0* file, void* buffer, unsigned int size);
LinkedForm_1403497f0* FUN_14069b3a0(unsigned int formID);

// Copies sizeof(T) bytes from the cursor into the value, one byte at a time.
template <class T>
inline void ReadValue(RecordCursor_1403497f0& cursor, T& value)
{
    char* out = (char*)&value;
    for (unsigned int i = 0; i < sizeof(T); ++i)
    {
        out[i] = *cursor.position++;
    }
}

void FUN_1403497f0(Settings_1403497f0* settings, SourceFile_1403497f0* file)
{
    RecordCursor_1403497f0 cursor;
    cursor.position = cursor.data;
    cursor.unk140 = 0;
    FUN_1401317f0(file, cursor.data, 0x138);

    bool oldFormat = file->formatVersion < 0x2E;

    unsigned int value;
    ReadValue(cursor, value);
    unsigned int linkIDA = 0;
    unsigned int linkIDB = 0;
    ReadValue(cursor, settings->unkC8);
    if (file->formatVersion >= 0x3D)
    {
        ReadValue(cursor, settings->unkC4);
    }
    ReadValue(cursor, settings->unkCC);
    ReadValue(cursor, settings->unkD0);
    ReadValue(cursor, settings->unkD4);
    ReadValue(cursor, settings->unkD8);
    ReadValue(cursor, settings->unkDC);
    if (file->formatVersion < 0x57)
    {
        cursor.position += 4;
    }
    ReadValue(cursor, settings->unkE0);
    ReadValue(cursor, settings->unk118);
    ReadValue(cursor, linkIDA);
    ReadValue(cursor, linkIDB);
    if (file->formatVersion < 0x4E)
    {
        LinkedForm_1403497f0* formA = FUN_14069b3a0(linkIDA);
        settings->linkA = formA ? (unsigned __int64)formA->formID : 0;
        LinkedForm_1403497f0* formB = FUN_14069b3a0(linkIDB);
        settings->linkB = formB ? (unsigned __int64)formB->formID : 0;
    }
    else
    {
        settings->linkA = linkIDA;
        settings->linkB = linkIDB;
    }
    if (file->formatVersion < 0x48)
    {
        settings->unkD8 = 0;
    }
    settings->value68 = value;

    if (oldFormat)
    {
        unsigned short oldFlags;
        ReadValue(cursor, oldFlags);
        settings->flags110 = oldFlags & 0x34FF;
    }
    else
    {
        ReadValue(cursor, settings->flags110);
    }
    ReadValue(cursor, settings->unk130);
    if (file->formatVersion < 0x43)
    {
        ReadValue(cursor, settings->unk136);
        cursor.position += 1;
    }
    if (file->formatVersion < 0x4C)
    {
        cursor.position += 1;
    }
    ReadValue(cursor, settings->unk137);
    if (oldFormat)
    {
        unsigned char extraFlags;
        ReadValue(cursor, extraFlags);
        settings->flags110 |= (extraFlags & 0xBB) << 14;
    }
    if (file->formatVersion < 0x4D)
    {
        cursor.position += 1;
    }
    ReadValue(cursor, settings->unkE4);
    if (file->formatVersion >= 0x36)
    {
        ReadValue(cursor, settings->unkEC);
        ReadValue(cursor, settings->unk10C);
        ReadValue(cursor, settings->unk132);
    }
    if (file->formatVersion >= 0x37)
    {
        ReadValue(cursor, settings->unk114);
        ReadValue(cursor, value);
        settings->value10 = value;
        ReadValue(cursor, value);
        settings->value18 = value;
        ReadValue(cursor, value);
        settings->value20 = value;
        ReadValue(cursor, value);
        settings->value28 = value;
        ReadValue(cursor, value);
        settings->value30 = value;
        ReadValue(cursor, value);
        settings->value38 = value;
        ReadValue(cursor, value);
        settings->value40 = value;
        if (file->formatVersion >= 0x7B)
        {
            ReadValue(cursor, value);
            settings->value48 = value;
        }
    }
    unsigned short version = file->formatVersion;
    if (version >= 0x43)
    {
        if (version < 0x6C)
        {
            float oldValue = 0.0f;
            ReadValue(cursor, oldValue);
            settings->unk136 = (unsigned char)(unsigned int)oldValue;
        }
        else
        {
            ReadValue(cursor, settings->unk136);
        }
    }
    if (file->formatVersion >= 0x4A)
    {
        ReadValue(cursor, settings->unkC0);
    }
    if (file->formatVersion >= 0x4B)
    {
        ReadValue(cursor, settings->unk134);
    }
    if (file->formatVersion >= 0x4D)
    {
        ReadValue(cursor, settings->unkF4);
    }
    if (file->formatVersion >= 0x67)
    {
        ReadValue(cursor, settings->unkF8);
    }
    if (file->formatVersion >= 0x69)
    {
        ReadValue(cursor, settings->unkFC);
    }
    if (file->formatVersion >= 0x57)
    {
        ReadValue(cursor, settings->unk108);
    }
}
}   // namespace f4m_1403497f0
