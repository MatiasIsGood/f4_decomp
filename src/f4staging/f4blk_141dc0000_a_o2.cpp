// src/f4staging/f4blk_141dc0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141dca010
namespace f4m_141dca010 {
struct Controller_141dca010 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Unused58();
    virtual void Unused59();
    virtual void Unused60();
    virtual void Unused61();
    virtual void Unused62();
    virtual void Unused63();
    virtual void Unused64();
    virtual void Unused65();
    virtual void Unused66();
    virtual void Unused67();
    virtual void Unused68();
    virtual void Unused69();
    virtual bool IsSupported();
};

// Keeps the previous velocity (+0x160 into +0x170) and clears the proxy's state (+0x70 of +0x470) when the controller
// reports no support (its virtual function 70).
void FUN_141dca010(Controller_141dca010* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<__m128*>(bytes + 0x170) = *reinterpret_cast<__m128*>(bytes + 0x160);
    if (!object->IsSupported()) {
        *reinterpret_cast<uint32_t*>(*reinterpret_cast<char**>(bytes + 0x470) + 0x70) = 0;
    }
}
}   // namespace f4m_141dca010

// @f4 0x141dca050
namespace f4m_141dca050 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object2
{
    const char* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual Object4* vf64();
    uint8_t pad8[0x468];
    void* m470;
};

struct Object4
{
    uint8_t pad0[0x60];
    void* m60;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, unsigned int);
};

struct StackObj30
{
    void* m0;
    int m8;
    unsigned int mc;
};

extern int DAT_145b02f18;
extern unsigned char DAT_142e44690[];
extern unsigned char DAT_14382a4d0[];
extern unsigned char DAT_142c630d0[];
extern "C" void* (*DAT_142c175d0)(int);
void FUN_141dcc1f0(void*, void*, void*, void*, void*);
void* FUN_141e1e2b0(void*, void*, void*, void*);

void FUN_141dca050(Object3* apArg1, void* apArg2, void* apArg3)
{
    StackObj30 tmp;
    Object* result = (Object*)DAT_142c175d0(DAT_145b02f18);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = (const char*)DAT_142e44690;
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    Object4* result2 = (Object4*)apArg1->vf64();
    if (result2 != 0)
    {
        void* value9 = result2->m60;
        if (result2->m60 != 0)
        {
            void* value4 = result2->m60;
            void* value5 = apArg1->m470;
            tmp.m0 = 0;
            tmp.m8 = 0;
            tmp.mc = 0x80000000;
            FUN_141dcc1f0(apArg1, value5, apArg2, &tmp, apArg3);
            FUN_141e1e2b0(value5, value4, apArg2, &tmp);
            tmp.m8 = 0;
            if ((int)tmp.mc >= 0)
            {
                Object5* obj = (Object5*)DAT_14382a4d0;
                obj->vf4(tmp.m0, (tmp.mc & 0x3fffffff) * 0x40);
            }
            value9 = value4;
        }
    }
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value10 = result->m8;
        result->m8->m0 = (const char*)DAT_142c630d0;
        value10->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value10->m10;
    }
}
}   // namespace f4m_141dca050

// @f4 0x141dca470
namespace f4m_141dca470 {
class Allocator_141dc0e00;

struct Record_141dca470
{
    __m128 unk00;         
    __m128 unk10;         
    uint32_t unk20;       
    uint32_t unk24;       
    uint32_t unk28;       
    uint32_t unk2c;       
    uint8_t unk30;        
    uint8_t unk31;        
};

struct Object2_141dca470
{
    Record_141dca470* items;  
    int32_t count;            
    uint32_t capacity;        
};

struct Container_141dca470
{
    uint8_t unk00[0x90];      
    Object2_141dca470 array;    
};

struct ObjectData_141dca470
{
    uint8_t unk08[0x2f8];           
    uint32_t flags;                 
    uint8_t unk304[0x16c];          
    Container_141dca470* container; 
};

class Object_141dca470
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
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
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void* unk200();

    ObjectData_141dca470 data; 
};

extern Allocator_141dc0e00 DAT_14382a4d0;

bool FUN_141d72440(void* context, Object_141dca470* object);
void FUN_1414d7200(void*,void*,int);

void FUN_141dca470(Object_141dca470* object, Record_141dca470* record)
{
    uint8_t flagBit = (uint8_t)(object->data.flags >> 17);
    if (flagBit & 1)
        return;
    if (!object->data.container)
        return;
    if (!object->unk200())
        return;
    void* context = object->unk200();
    if (!FUN_141d72440(context, object))
        return;
    if (record->unk20 == 0x7fffffff)
        return;
    Object2_141dca470* array = &object->data.container->array;
    if (array->count == (array->capacity & 0x3fffffff))
        FUN_1414d7200(reinterpret_cast<uint8_t*>(&DAT_14382a4d0), (void*)array, 0x40);
    Record_141dca470* dest = array->items + array->count;
    if (dest) {
        dest->unk00 = record->unk00;
        dest->unk10 = record->unk10;
        dest->unk20 = record->unk20;
        dest->unk24 = record->unk24;
        dest->unk28 = record->unk28;
        dest->unk2c = record->unk2c;
        dest->unk30 = record->unk30;
        dest->unk31 = record->unk31;
    }
    ++array->count;
}
}   // namespace f4m_141dca470

// @f4 0x141dca560
namespace f4m_141dca560 {
class bhkCharRigidBodyController;

// src: RTTI (slot 41 of bhkCharRigidBodyController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dca560(bhkCharRigidBodyController* object)
{
}
}   // namespace f4m_141dca560

// @f4 0x141dca570
namespace f4m_141dca570 {
// src: PC_PDB_2019 0x141dca570
// bhkCharRigidBodyController::CreateInstance

class bhkWorld;
class hknpBSWorld;
class hknpBSCharacterRigidBody;
class bhkCharRigidBodyController;

// Thread-local engine flag (unnamed in the shared symbol map).
extern __declspec(thread) char DAT_146a8d539;

// Engine bodies that have no name in the shared symbol map.
void FUN_141d6d890(hknpBSWorld* a_world);
void FUN_141d6d8b0(hknpBSWorld* a_world);
void FUN_141d6d8f0(hknpBSWorld* a_world);
hknpBSWorld* FUN_141d7f880(bhkCharRigidBodyController* a_object);

class hknpBSWorld
{
};

class hknpBSCharacterRigidBody
{
public:
	void setWorld(hknpBSWorld* a_world);

	char m_prefix[0x10];
	int m_mark;   // 0x10
};

class bhkWorld
{
public:
	char m_prefix[0x60];
	hknpBSWorld* spWorldNP;   // 0x60
};

// The controller's vtable: CreateInstance first, then the inherited slots, and the
// value query it uses after them. Only the position of that query matters here.
class bhkNPCollisionObject
{
public:
	virtual void CreateInstance(bhkWorld& arWorld);
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v50();
	virtual void v51();
	virtual void v52();
	virtual void v53();
	virtual void v54();
	virtual void v55();
	virtual void v56();
	virtual void v57();
	virtual void v58();
	virtual void v59();
	virtual void v60();
	virtual void v61();
	virtual void v62();
	virtual void v63();
	virtual void v64();    // slot 64
	virtual void GetMark(int* apValue);   // slot 65: 0x208
};

class bhkCharacterRigidBody
{
public:
	char m_prefix[0x10];
	hknpBSCharacterRigidBody* pRigidBody;   // 0x10
};

class bhkCharRigidBodyController : public bhkNPCollisionObject
{
public:
	virtual void CreateInstance(bhkWorld& arWorld);

	char m_prefix[0x458];              // up to 0x460
	bhkCharacterRigidBody CharRigidBody;   // 0x460
};

void bhkCharRigidBodyController::CreateInstance(bhkWorld& arWorld)
{
	bhkNPCollisionObject::CreateInstance(arWorld);

	int mode = 1;
	hknpBSWorld* pWorld;
	if (DAT_146a8d539 == 0)
	{
		if (&arWorld != 0)
		{
			pWorld = arWorld.spWorldNP;
			if (pWorld != 0)
			{
				FUN_141d6d890(pWorld);
			}
		}
		else
		{
			pWorld = 0;
		}
	}
	else
	{
		mode = 2;
		pWorld = 0;
	}

	hknpBSCharacterRigidBody* pBody = CharRigidBody.pRigidBody;
	pBody->setWorld(FUN_141d7f880(this));
	int mark;
	GetMark(&mark);
	CharRigidBody.pRigidBody->m_mark = mark;
	if (pWorld != 0)
	{
		if (mode == 0)
		{
			FUN_141d6d8f0(pWorld);
		}
		else
		{
			FUN_141d6d8b0(pWorld);
		}
	}
}
}   // namespace f4m_141dca570

// @f4 0x141dca640
namespace f4m_141dca640 {
// src: PC_PDB_2019 0x141dca640

extern __declspec(thread) bool DAT_146a8d539;

class hknpBSWorld;

void FUN_141d6d890(hknpBSWorld* apWorld);
void FUN_141d6d8b0(hknpBSWorld* apWorld);
void FUN_141d6d8f0(hknpBSWorld* apWorld);

struct bhkWorld
{
    uint8_t aucHeader[0x60];
    hknpBSWorld* pWorld;
};

class hknpBSCharacterRigidBody
{
public:
    void setWorld(hknpBSWorld* apWorld);
    void addWorldSubscriptions();

    uint8_t aucHeader[0x10];
    uint32_t uiCollisionFilterInfo;
};

class bhkNPCollisionObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void GetCollisionFilterInfo(uint32_t& aruiFilterInfo) const;

    void AddToWorld(bhkWorld* apWorld);
};

class bhkCharRigidBodyController : public bhkNPCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);

    uint8_t aucData[0x468];
    hknpBSCharacterRigidBody* pCharacterRigidBody;
};

hknpBSWorld* FUN_141d7f880(bhkCharRigidBodyController* apController);

// Read access to the physics world for the scope of a call; skipped while the thread already holds it.
struct WorldReadLock
{
    enum Mode
    {
        kWrite = 0,
        kRead = 1,
        kNone = 2
    };

    hknpBSWorld* pWorld;
    int32_t iMode;

    void Enter(bhkWorld* apWorld)
    {
        iMode = kRead;
        if (!DAT_146a8d539)
        {
            pWorld = apWorld ? apWorld->pWorld : 0;
            if (pWorld)
                FUN_141d6d890(pWorld);
        }
        else
        {
            iMode = kNone;
            pWorld = 0;
        }
    }

    void Leave()
    {
        if (pWorld)
        {
            if (iMode == kWrite)
                FUN_141d6d8f0(pWorld);
            else
                FUN_141d6d8b0(pWorld);
        }
    }
};

void bhkCharRigidBodyController::AddToWorld(bhkWorld& arWorld)
{
    bhkNPCollisionObject::AddToWorld(&arWorld);
    WorldReadLock lock;
    lock.Enter(&arWorld);
    hknpBSCharacterRigidBody* characterBody = pCharacterRigidBody;
    characterBody->setWorld(FUN_141d7f880(this));
    uint32_t filterInfo;
    GetCollisionFilterInfo(filterInfo);
    pCharacterRigidBody->uiCollisionFilterInfo = filterInfo;
    pCharacterRigidBody->addWorldSubscriptions();
    lock.Leave();
}
}   // namespace f4m_141dca640

// @f4 0x141dca720
namespace f4m_141dca720 {
struct hknpBSWorld;
class hknpBSCharacterRigidBody;

// Thread-local flag: the current thread already holds the physics world lock.
extern __declspec(thread) bool DAT_146a8d539;

extern void FUN_141d6d890(hknpBSWorld* world);
extern void FUN_141d6d8b0(hknpBSWorld* world);
extern void FUN_141d6d8f0(hknpBSWorld* world);
extern void FUN_141d7f640(void* collisionObject);
extern void FUN_141e1e240(hknpBSCharacterRigidBody* body);

struct bhkWorld {
    uint8_t unknown00[0x60];
    hknpBSWorld* worldLock;
};

class bhkCharacterController {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55();
    virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63();
    virtual bhkWorld* GetWorld();
};

class bhkCharRigidBodyController : public bhkCharacterController {
public:
    void RemoveFromWorld();

    uint8_t baseFields[0x470 - 8];
    hknpBSCharacterRigidBody* characterRigidBody;
};

// src: PC_PDB_2019 0x141dca720
void bhkCharRigidBodyController::RemoveFromWorld()
{
    bhkWorld* world = GetWorld();
    int lockMode = 1;
    hknpBSWorld* lockedWorld;
    if (!DAT_146a8d539) {
        if (world) {
            lockedWorld = world->worldLock;
            if (lockedWorld)
                FUN_141d6d890(lockedWorld);
        } else {
            lockedWorld = 0;
        }
    } else {
        lockMode = 2;
        lockedWorld = 0;
    }

    FUN_141d7f640(this);
    FUN_141e1e240(characterRigidBody);

    if (lockedWorld) {
        if (lockMode == 0)
            FUN_141d6d8f0(lockedWorld);
        else
            FUN_141d6d8b0(lockedWorld);
    }
}
}   // namespace f4m_141dca720

// @f4 0x141dca7d0
namespace f4m_141dca7d0 {
class hknpShape {};
class hknpBSWorld {};
struct hknpBodyId { unsigned int m_id; };

class bhkCharacterControllerCinfo
{
public:
    unsigned char pad0[0x10];
    unsigned int m_ui10;
    unsigned char pad1[4];
    void* m_p18;
    unsigned char pad2[0xa0 - 0x20];
};

struct bhkCharacterRigidBodyCinfo
{
    unsigned char pad0[0x10];
    unsigned int m_ui10;
    hknpShape* m_pShape;
    unsigned char pad1[0x30 - 0x20];
    hkVector4f m_v30;
    unsigned char pad1b[0x58 - 0x40];
    float m_f58;
    unsigned char pad2[0x70 - 0x5c];
    hkVector4f m_v70;
    float m_f80;
    unsigned char pad3[0x8c - 0x84];
    float m_f8c;
    float m_f90;
};

class hknpBSCharacterRigidBody
{
public:
    unsigned char pad0[0x10];
    unsigned int m_bodyId;
    void setWorld(hknpBSWorld* pWorld);
};

class bhkCharacterRigidBody
{
public:
    void* m_p0;
    void* m_p8;
    hknpBSCharacterRigidBody* m_spCharRigidObject;
    void Init(bhkCharacterRigidBodyCinfo const& info);
};

class bhkCharacterController
{
protected:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void GetBodyId(hknpBodyId& id);

    void Init(bhkCharacterControllerCinfo const& info);

public:
    hknpShape* GetShape() const;
    void SetPosition(hkVector4f const& pos, bool clear, bool teleport);
    void SetBSReference(unsigned int id, void* ref);

    unsigned char pad0[0x158 - 8];
    float m_f158;
    float m_f15c;
    unsigned char pad1[0x1d0 - 0x160];
    hkVector4f m_v1d0;
    unsigned char pad2[0x450 - 0x1e0];
};

class hknpCharacterRigidBodyListener
{
public:
    unsigned char pad0[0x10];
};

class bhkCharRigidBodyControllerCinfo : public bhkCharacterControllerCinfo
{
public:
    bhkCharacterRigidBodyCinfo RBInfo;
};

class bhkCharRigidBodyController : public bhkCharacterController, public hknpCharacterRigidBodyListener
{
public:
    bhkCharacterRigidBody body;
private:
    void Init(bhkCharRigidBodyControllerCinfo& arInfo);
};

extern "C" float DAT_146542c1c;
extern "C" float DAT_142c48d60;
extern "C" hknpBSWorld* FUN_141d7f880(void* obj);

// src: PC_PDB_2019 0x141dca7d0
void bhkCharRigidBodyController::Init(bhkCharRigidBodyControllerCinfo& arInfo)
{
    bhkCharacterRigidBodyCinfo& info = arInfo.RBInfo;
    info.m_v70 = m_v1d0;
    info.m_f58 = 4.0f;
    bhkCharacterController::Init(arInfo);
    hknpShape* pShape = GetShape();
    info.m_ui10 = arInfo.m_ui10;
    info.m_pShape = pShape;
    info.m_f8c = 0.05f;
    info.m_f90 = 1.0e-6f;
    info.m_f80 = 3.14159265358979323846f / 3.0f;
    body.Init(info);

    if (arInfo.m_p18)
    {
        hknpBSCharacterRigidBody* rb = body.m_spCharRigidObject;
        hknpBSWorld* world = FUN_141d7f880(this);
        rb->setWorld(world);
        hknpBodyId id;
        GetBodyId(id);
        body.m_spCharRigidObject->m_bodyId = id.m_id;
    }

    float fScale = 0.0f;
    m_f158 = DAT_146542c1c;
    if (DAT_146542c1c > 0.0f)
        fScale = DAT_142c48d60 / DAT_146542c1c;
    m_f15c = fScale;
    SetPosition(arInfo.RBInfo.m_v30, true, true);
    SetBSReference(0x3e9, this);
}
}   // namespace f4m_141dca7d0

// @f4 0x141dca900
namespace f4m_141dca900 {
class Object;
struct Local8;
struct Type2_470;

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
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65(void*);
	char pad08[0x468];
	Type2_470* p470;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Type2_470
{
	char pad00[0x10];
	unsigned int u10;
};

unsigned __int64 FUN_141d7f880();
void FUN_141e1d3f0(Type2_470*, unsigned __int64);

void FUN_141dca900(Object* apThis)
{
	Local8 kLocal8;
	Type2_470* v0 = apThis->p470;
	unsigned __int64 r0 = FUN_141d7f880();
	FUN_141e1d3f0(v0, r0);
	apThis->V65(&kLocal8);
	unsigned int v1 = kLocal8.u0;
	apThis->p470->u10 = v1;
}
}   // namespace f4m_141dca900

// @f4 0x141dcadd0
namespace f4m_141dcadd0 {
void FUN_141d7f7c0(void*, void*);

void* FUN_141dcadd0(void* apArg1, void* apArg2)
{
    FUN_141d7f7c0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141dcadd0

// @f4 0x141dcadf0
namespace f4m_141dcadf0 {
void FUN_141d7f660();

void FUN_141dcadf0(void)
{
    FUN_141d7f660();
    return;
}
}   // namespace f4m_141dcadf0

// @f4 0x141dcae00
namespace f4m_141dcae00 {
struct Object_141dcae00;
struct Object2_141dcae00;
struct Object3_141dcae00;

struct Object_141dcae00
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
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
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void* unk208(void*);
    virtual Object2_141dcae00* unk210();
    uint8_t pad8[0x468];
    Object3_141dcae00* m470; 
};

struct Object2_141dcae00
{
    uint8_t pad0[0x48];
    void* m48; 
};

struct Object3_141dcae00
{
    uint8_t pad0[0x20];
    void* m20; 
    uint8_t pad28[0x570];
    void* m598; 
};

struct StackObj20_141dcae00
{
    uint16_t m0;              
    uint16_t m2Parts[2];      
    uint32_t m8;              
    void* m10;                
};

void* FUN_1417699f0(void*, void*);

bool FUN_141dcae00(Object_141dcae00* apArg1, void* apArg2)
{
    int tmp;
    StackObj20_141dcae00 tmp2;
    apArg1->unk208(&tmp);
    if (tmp != 0x7fffffff)
    {
        Object2_141dcae00* result2 = (Object2_141dcae00*)apArg1->unk210();
        if ((void*)result2->m48 != (void*)apArg2)
        {
            apArg1->unk208(&tmp);
            Object3_141dcae00* value4 = apArg1->m470;
            tmp2.m0 = 0x20;
            *(uint32_t*)tmp2.m2Parts = 0x140100;
            tmp2.m10 = apArg2;
            tmp2.m8 = tmp;
            Object3_141dcae00* value5 = value4;
            if (value4 != 0)
            {
                value5 = (Object3_141dcae00*)value4->m20;
            }
            FUN_1417699f0(value5->m598, &tmp2);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141dcae00

// @f4 0x141dcaeb0
namespace f4m_141dcaeb0 {
class bhkWorld;

class hknpCharacterRigidBodyListener
{
public:
    virtual ~hknpCharacterRigidBodyListener();

    char pad08[8];
};

class hknpCharacterRigidBody
{
public:
    void setListener(hknpCharacterRigidBodyListener* apListener);

    char pad00[0x70];
    int m_unused70;             // 0x70
};

class bhkCharacterController
{
public:
    virtual ~bhkCharacterController();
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
    virtual void Slot46(bhkWorld* apWorld);
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void SetWorldImpl(bhkWorld* apNewWorld);
    virtual bhkWorld* GetWorldImpl();
    virtual void GetSlot65(int* apOut);

    char pad08[0x450 - 0x8];
};

struct bhkCharacterRigidBody
{
    char pad00[0x10];
    hknpCharacterRigidBody* pRigidBody;     // 0x10
    char pad18[0x20 - 0x18];
};

class bhkCharacterPointCollector
{
public:
    virtual ~bhkCharacterPointCollector();
    virtual void Slot1();
    virtual void Reset();

    char pad08[0x3f0 - 0x8];
    int iWorldValue;                        // 0x3f0
    char pad3f4[0x400 - 0x3f4];
    bhkWorld* pWorld;                       // 0x400
    char pad408[0x420 - 0x408];
};

class bhkCharRigidBodyController : public bhkCharacterController, public hknpCharacterRigidBodyListener
{
public:
    virtual void SetWorldImpl(bhkWorld* apNewWorld);

    bhkCharacterRigidBody CharRigidBody;            // 0x460
    bhkCharacterPointCollector PointCollector;      // 0x480
};

// src: PC_PDB_2019 0x141dcaeb0
void bhkCharRigidBodyController::SetWorldImpl(bhkWorld* apNewWorld)
{
    bhkWorld* pCurrentWorld = GetWorldImpl();
    if (pCurrentWorld == apNewWorld)
        return;
    if (pCurrentWorld)
    {
        if (CharRigidBody.pRigidBody)
            CharRigidBody.pRigidBody->setListener(0);
        Slot47();
    }
    if (apNewWorld)
    {
        Slot46(apNewWorld);
        hknpCharacterRigidBodyListener* pListener = this;
        if (CharRigidBody.pRigidBody)
            CharRigidBody.pRigidBody->setListener(pListener);
    }
    int value;
    GetSlot65(&value);
    PointCollector.iWorldValue = value;
    PointCollector.pWorld = apNewWorld;
    PointCollector.Reset();
    CharRigidBody.pRigidBody->m_unused70 = 0;
}
}   // namespace f4m_141dcaeb0

// @f4 0x141dcaf70
namespace f4m_141dcaf70 {
typedef uint64_t (*MemberCallback141dcaf70_11)(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback141dcaf70_27)(uint64_t);
uint64_t FUN_141d80ff0(uint64_t, uint32_t);

uint64_t FUN_141dcaf70(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    (*reinterpret_cast<const MemberCallback141dcaf70_11*>(value61 + 0x208))(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value231 = outputValue1;
    if (!(value231 == 0x7fffffff)) {
        const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult391 = (*reinterpret_cast<const MemberCallback141dcaf70_27*>(value331 + 0x210))(arg1);
        const uint32_t value451 = *reinterpret_cast<const uint32_t*>(callResult391 + 0x6c);
        if (!((value451 + 1) != 0)) {
            const uint64_t callResult551 = FUN_141d80ff0(arg1, (value451 + 1));
            if (!(static_cast<uint8_t>(callResult551) == 0)) {
                const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x470);
                const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value641 + 0x20);
                if (!(value711 == 0)) {
                    const uint64_t value801 = *reinterpret_cast<const uint64_t*>(value711 + 0x6d0);
                    return value801;
                } else {
                    return static_cast<uint64_t>(0);
                }
            } else {
                return static_cast<uint64_t>(0);
            }
        } else {
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x470);
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value641 + 0x20);
            if (!(value711 == 0)) {
                const uint64_t value801 = *reinterpret_cast<const uint64_t*>(value711 + 0x6d0);
                return value801;
            } else {
                return static_cast<uint64_t>(0);
            }
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_141dcaf70

// @f4 0x141dcafe0
namespace f4m_141dcafe0 {
extern float DAT_142c67568;

float FUN_141dcafe0()
{
    return DAT_142c67568;
}
}   // namespace f4m_141dcafe0

// @f4 0x141dcaff0
namespace f4m_141dcaff0 {
// Always returns zero.
float FUN_141dcaff0()
{
    return 0.0f;
}
}   // namespace f4m_141dcaff0
