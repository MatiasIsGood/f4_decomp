// src/f4staging/f4blk_140ae0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140aed0b0
namespace f4m_140aed0b0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};



unsigned char FUN_140aed0b0(Object* apThis, Arg1* apArg1)
{
	if (apThis->u0 == apArg1->u0)
	{
	if (apThis->u8 == apArg1->u8)
	{
	if (apThis->uc == apArg1->uc)
	{
	if (apThis->u10 == apArg1->u10)
	{
	if (apThis->u14 == (unsigned char)apArg1->u14)
	{
	if (apThis->u15 == (unsigned char)apArg1->u15)
	{
	if (apThis->u16 == (unsigned char)apArg1->u16)
	{
	unsigned char v0 = apArg1->u17;
	if (apThis->u17 == (unsigned char)v0)
	{
	return 1;
	}
	}
	}
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140aed0b0

// @f4 0x140aed100
namespace f4m_140aed100 {
struct Localm48;
struct Object;

struct Member20_Localm48
{
	char data[0x8];
};

struct Localm48
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	char pad18[0x8];
	Member20_Localm48 k20;
	char pad28[0x18];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

extern char DAT_142d1a378[];
extern char DAT_142d1a3a4[];
extern char DAT_142d1a3b0[];
extern char DAT_142d1a3c0[];
extern char DAT_142d1a3d0[];
extern char DAT_142d1a3e0[];
extern char DAT_142d1a3f0[];
extern char DAT_142d1a400[];
void FUN_1420f0780(void*);
unsigned __int64 FUN_141b42900(Object*);
void FUN_1420f10c0(void*, void*, unsigned __int64);
void FUN_1420f1210(void*, void*, unsigned int);
void FUN_1420f11a0(void*, void*, unsigned int);
void FUN_1420f1130(void*, void*, unsigned int);
void FUN_140a41b80(void*);
void FUN_1420b9c80(unsigned __int64, void*, unsigned __int64);

void FUN_140aed100(Object* apThis)
{
	Localm48 kLocalm48;
	FUN_1420f0780(&kLocalm48);
	unsigned __int64 r1 = FUN_141b42900(apThis);
	FUN_1420f10c0(&kLocalm48, DAT_142d1a378, r1);
	FUN_1420f1210(&kLocalm48, DAT_142d1a3a4, apThis->u8);
	FUN_1420f1210(&kLocalm48, DAT_142d1a3b0, apThis->uc);
	FUN_1420f11a0(&kLocalm48, DAT_142d1a3c0, apThis->u10);
	FUN_1420f1130(&kLocalm48, DAT_142d1a3d0, apThis->u15);
	FUN_1420f1130(&kLocalm48, DAT_142d1a3e0, apThis->u14);
	FUN_1420f1130(&kLocalm48, DAT_142d1a3f0, apThis->u16);
	FUN_1420f1130(&kLocalm48, DAT_142d1a400, apThis->u17);
	FUN_140a41b80(&kLocalm48.k20);
	if (((unsigned char)(kLocalm48.u8 >> 6) & 1))
	{
	FUN_1420b9c80(kLocalm48.u0, &kLocalm48, kLocalm48.u10);
	}
}
}   // namespace f4m_140aed100

// @f4 0x140aed200
namespace f4m_140aed200 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint8_t unk00[0x20];
    BSHandleRefObject handleRefObject;
};

struct RefPointer
{
    TESObjectREFR* object;
};

void FUN_14000ab60(const uint32_t& handle, RefPointer& out);
void FUN_1403fc990(TESObjectREFR* ref);

struct HandleOwner
{
    uint8_t unk00[0x58];
    uint32_t handle;

    void FUN_140aed200(const uint32_t& newHandle);
};

void HandleOwner::FUN_140aed200(const uint32_t& newHandle)
{
    RefPointer ref = {0};
    FUN_14000ab60(newHandle, ref);
    TESObjectREFR* object = ref.object;
    if (object)
    {
        handle = newHandle;
        FUN_1403fc990(object);
        object->handleRefObject.DecRefHandle();
    }
}
}   // namespace f4m_140aed200

// @f4 0x140aed430
namespace f4m_140aed430 {
struct QueryArray_140aed430
{
    BSTArrayHeapAllocator allocator;    
    uint32_t size;                      
    uint8_t unk14[0x84];                
    uint8_t mode;                       
};

void FUN_140af0410(QueryArray_140aed430* array);
void FUN_140af6ec0(void* context, void* source, uint8_t* result, QueryArray_140aed430* array);
void FUN_141b10fc0(uint32_t* size);
void FUN_141b11250(QueryArray_140aed430* array);

void FUN_140aed430(void* context, void* source)
{
    QueryArray_140aed430 array;
    FUN_140af0410(&array);


    array.mode = 0;
    struct R { uint8_t v; }; R r = R(); uint8_t& result = r.v;
    FUN_140af6ec0(context, source, &result, &array);

    if (array.allocator.data)
    {
        array.allocator.Deallocate();
        array.size = 0;
    }
    FUN_141b10fc0(&array.size);
    FUN_141b11250(&array);
}
}   // namespace f4m_140aed430

// @f4 0x140aed4c0
namespace f4m_140aed4c0 {
// The part at +0x60 of the owner below; FUN_140aa1470 is its member taking one flag.
struct OwnedPart_140aed4c0
{
	void FUN_140aa1470(bool a_flag);
};

// An object with a part at +0x60 (its earlier fields are not known here).
struct PartOwner_140aed4c0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	OwnedPart_140aed4c0 m_part;  // 60

	void FUN_140aed4c0();
};

// Forwards to the part at +0x60 with the flag set.
void PartOwner_140aed4c0::FUN_140aed4c0()
{
	m_part.FUN_140aa1470(true);
}
}   // namespace f4m_140aed4c0

// @f4 0x140aed4e0
namespace f4m_140aed4e0 {
// src: reasoned name. The fields this function touches.
struct Record_140aed4e0 {
    char unk0[0x58];
    uint32_t value;  // 58
    char unk5c[0x4];
    void* part;  // 60
    char unk68[0x10];
    bool flag;  // 78
};

extern uint32_t DAT_1438cce04;  // the default value

void FUN_140aa1470(void* part, bool flag);  // works on the part

// src: reasoned name. Resets the value, works on the part at +0x60 with true and sets the flag at +0x78.
void FUN_140aed4e0(Record_140aed4e0* record)
{
    record->value = DAT_1438cce04;
    FUN_140aa1470(&record->part, true);
    record->flag = true;
}
}   // namespace f4m_140aed4e0

// @f4 0x140aed510
namespace f4m_140aed510 {
void FUN_1412b9820(void* a_member, int a_value);

// A 32-byte member object.
struct Member_140aed510
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
};

// An object with a member object at +0x58 and a flag byte at +0x78.
struct Owner_140aed510
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	Member_140aed510 m_member;  // 58
	bool m_flag;                // 78

	void FUN_140aed510();
};

// Sets the flag, then passes the member object and 0 to FUN_1412b9820.
void Owner_140aed510::FUN_140aed510()
{
	m_flag = true;
	FUN_1412b9820(&m_member, 0);
}
}   // namespace f4m_140aed510

// @f4 0x140aed530
namespace f4m_140aed530 {
class PairCheckValue;

// src: reasoned name. An object with two pointers that must both be set.
struct PairCheckObject {
    void* first;   // 00
    void* second;  // 08
};

PairCheckValue* FUN_1401a7c70(PairCheckObject* object);                 // the value for the object
bool FUN_140aed570(PairCheckObject* object, PairCheckValue* value);    // the test

// src: reasoned name (one instance of a test template). True when both pointers are set and the object passes
// 0x140aed570 with its value.
bool FUN_140aed530(PairCheckObject* object)
{
    if (object->first && object->second && FUN_140aed570(object, FUN_1401a7c70(object))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140aed530

// @f4 0x140aed570
namespace f4m_140aed570 {
class TESForm {
public:
	virtual ~TESForm();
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
	static TESForm* GetFormByNumericID(uint32_t aiID);
	uint8_t pad8[0x0C];
	uint32_t uiFormID;
	uint8_t pad18[2];
	uint8_t cFormType;
};

struct BlockFlags { uint32_t unk00 : 20; unsigned int bBlocked : 1; uint32_t unk21 : 11; };

class TBO_InstanceData {
public:
	uint8_t pad[0x110];
	BlockFlags flags;
};

class ExtraDataList {
public:
	bool HasQuestObjectAlias() const;
	TBO_InstanceData* GetInstanceData() const;
};

class TESObject : public TESForm {
};

class TESBoundObject : public TESObject {
public:
	virtual bool CanBeUsed(TBO_InstanceData* apInstance);
};

class TESFullName {
public:
	static uint32_t GetFullNameLength(TESForm* apForm);
};

class TESContainer {
public:
	static bool IsGold(const TESObject* apObject);
};

class BGSDefaultObjectManager {
public:
	uint8_t pad[0xA10];
	void* pObject;
};

template <class T> class BSTSingletonImplicit {
public:
	static T& QInstance();
};

class BGSKeywordHolder {
public:
	virtual ~BGSKeywordHolder();
	virtual bool Check(void* apKeyword, TBO_InstanceData* apInstance);
};

class TESObjectWEAP : public TESBoundObject {
public:
	uint8_t pad[0x2A8 - sizeof(TESBoundObject)];
	BlockFlags flags;
};

class TESObjectARMO : public TESBoundObject {
public:
	uint8_t pad[0x138 - sizeof(TESBoundObject)];
	BGSKeywordHolder Keywords;
	uint8_t pad2[0x16C - 0x140];
	uint8_t ucFlags;
};

class BGSInventoryItem {
public:
	class Stack {
	public:
		uint8_t pad[0x18];
		ExtraDataList* spExtra;
	};
	TESBoundObject* pObject;
	Stack* spStackData;
	static bool IsValidItem(const BGSInventoryItem& arItem, const Stack* apStack);
};

struct QuestHolder { uint8_t pad[0xA30]; uint32_t uiCount; };
extern QuestHolder* DAT_145aa4388;

class InventoryUserUIUtils {
public:
	static bool IsValidItem(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack);
};

// src: PC_PDB_2019 0x140aed570
bool InventoryUserUIUtils::IsValidItem(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack)
{
	if (!arItem.pObject)
		return false;

	TESForm* pForm = TESForm::GetFormByNumericID(arItem.pObject->uiFormID);
	bool bFound = pForm != 0;
	if (pForm) {
		if (apStack->spExtra->HasQuestObjectAlias() && DAT_145aa4388->uiCount > 0)
			return false;
		if (bFound) {
			TBO_InstanceData* pInstance = apStack->spExtra->GetInstanceData();
			TESBoundObject* pObject = arItem.pObject;
			TESObjectWEAP* pWeapon = pObject->cFormType == 0x2B ? (TESObjectWEAP*)pObject : 0;
			TESObjectARMO* pArmor = pObject->cFormType == 0x2C ? (TESObjectARMO*)pObject : 0;

			if (TESFullName::GetFullNameLength(pObject) == 0)
				return false;
			if (pWeapon) {
				bool bBlocked = pInstance ? pInstance->flags.bBlocked : pWeapon->flags.bBlocked;
				if (bBlocked)
					return false;
			}
			if (pArmor) {
				uint8_t ucMasked = (uint8_t)(pArmor->ucFlags >> 1);
				if (!((uint8_t)~ucMasked & 1))
					return false;
				BGSDefaultObjectManager& rManager = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
				if (pArmor->Keywords.Check(rManager.pObject, pInstance))
					return false;
			}
			if (pObject->CanBeUsed(pInstance)) {
				if (!TESContainer::IsGold(pObject)) {
					bFound = true;
					return bFound;
				}
			}
			return false;
		}
	}
	return bFound;
}
}   // namespace f4m_140aed570

// @f4 0x140aed740
namespace f4m_140aed740 {
extern __int64 DAT_1458d4980;
__int64 FUN_1401a3650(__int64, __int64);
void FUN_140aed830(__int64, __int64, int, __int64, unsigned char);
void FUN_140af1da0(__int64, __int64);
void FUN_141b10d00(__int64);
void FUN_141b10fc0(__int64);
void FUN_141b114b0(__int64);
void FUN_1420c74f0(__int64, __int64, int, int);

void FUN_140aed740(__int64 obj, __int64 obj2, __int64 unused, int unused2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        int third;
        int unused1;
        int fourth;
        int unused2;
    } locals;
    __int64 value;
    __int64 ptr3;
    if ((*(int*)((char*)obj2 + 8) & 143) == 9) {
        FUN_1420c74f0(*(__int64*)obj2, *(__int64*)((char*)obj2 + 0x10), 0, (unsigned int)-1);
    }
    __int64 ptr = FUN_1401a3650(DAT_1458d4980, obj);
    __int64 ptr2 = ptr;
    if (ptr != 0) {
        if (*(__int64*)ptr != 0) {
            value = (__int64)&locals.fourth;
            locals.first = 0;
            locals.second = 0;
            locals.third = (unsigned int)0;
            FUN_141b10d00(value);
            FUN_140af1da0(*(__int64*)ptr2, (__int64)&locals);
            if ((*(int*)((char*)obj + 8) & (-2147483647 - 1)) != 0) {
                ptr3 = obj + 16;
            } else {
                ptr3 = *(__int64*)((char*)obj + 0x10);
            }
            FUN_140aed830(obj2, ptr2, (unsigned int)*(unsigned short*)ptr3, (__int64)&locals, 0);
            if (locals.second != 0) {
                FUN_141b114b0((__int64)&locals);
                locals.fourth = (unsigned int)0;
            }
            FUN_141b10fc0((__int64)&locals.fourth);
        }
    }
}
}   // namespace f4m_140aed740
