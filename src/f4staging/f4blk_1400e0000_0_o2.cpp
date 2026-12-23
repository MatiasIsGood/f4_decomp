// src/f4staging/f4blk_1400e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>

// @f4 0x1400e00d0
namespace f4m_1400e00d0 {
// src: PC_PDB_2019 0x1400e00d0

class HandleManager;
class TESWorldSpace;
class TESObjectCELL;
class TESObjectREFR;

class BSHandleRefObject
{
public:
	virtual void* GetRTTI();
	virtual void DeleteThis();

	unsigned int m_uiRefCount;
};

template <unsigned int FREE, unsigned int AGE>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}

	unsigned int m_bits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T>
class NiPointer
{
public:
	T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	__declspec(noalias) static bool GetSmartPointer(
		const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
		NiPointer<T>& aspPointer);
};

class TESObjectCELL
{
public:
	char _pad_00[0x40];
	unsigned char cCellFlags;
	char _pad_41[0xc8 - 0x41];
	TESWorldSpace* pWorldSpace;
};

class TESObjectREFR
{
public:
	virtual void* GetRTTI();
	virtual void DeleteThis();
	virtual void Virt002();
	virtual void Virt003();
	virtual void Virt004();
	virtual void Virt005();
	virtual void Virt006();
	virtual void Virt007();
	virtual void Virt008();
	virtual void Virt009();
	virtual void Virt00a();
	virtual void Virt00b();
	virtual void Virt00c();
	virtual void Virt00d();
	virtual void Virt00e();
	virtual void Virt00f();
	virtual void Virt010();
	virtual void Virt011();
	virtual void Virt012();
	virtual void Virt013();
	virtual void Virt014();
	virtual void Virt015();
	virtual void Virt016();
	virtual void Virt017();
	virtual void Virt018();
	virtual void Virt019();
	virtual void Virt01a();
	virtual void Virt01b();
	virtual void Virt01c();
	virtual void Virt01d();
	virtual void Virt01e();
	virtual void Virt01f();
	virtual void Virt020();
	virtual void Virt021();
	virtual void Virt022();
	virtual void Virt023();
	virtual void Virt024();
	virtual void Virt025();
	virtual void Virt026();
	virtual void Virt027();
	virtual void Virt028();
	virtual void Virt029();
	virtual void Virt02a();
	virtual void Virt02b();
	virtual void Virt02c();
	virtual void Virt02d();
	virtual void Virt02e();
	virtual void Virt02f();
	virtual void Virt030();
	virtual void Virt031();
	virtual void Virt032();
	virtual void Virt033();
	virtual void Virt034();
	virtual void Virt035();
	virtual void Virt036();
	virtual void Virt037();
	virtual void Virt038();
	virtual void Virt039();
	virtual void Virt03a();
	virtual void Virt03b();
	virtual void Virt03c();
	virtual void Virt03d();
	virtual void Virt03e();
	virtual void Virt03f();
	virtual void Virt040();
	virtual void Virt041();
	virtual void Virt042();
	virtual void Virt043();
	virtual void Virt044();
	virtual void Virt045();
	virtual void Virt046();
	virtual void Virt047();
	virtual void Virt048();
	virtual void Virt049();
	virtual void Virt04a();
	virtual void Virt04b();
	virtual void Virt04c();
	virtual void Virt04d();
	virtual void Virt04e();
	virtual void Virt04f();
	virtual void Virt050();
	virtual void Virt051();
	virtual void Virt052();
	virtual void Virt053();
	virtual void Virt054();
	virtual void Virt055();
	virtual void Virt056();
	virtual void Virt057();
	virtual void Virt058();
	virtual void Virt059();
	virtual void Virt05a();
	virtual void Virt05b();
	virtual void Virt05c();
	virtual void Virt05d();
	virtual void Virt05e();
	virtual void Virt05f();
	virtual void Virt060();
	virtual void Virt061();
	virtual void Virt062();
	virtual void Virt063();
	virtual void Virt064();
	virtual void Virt065();
	virtual void Virt066();
	virtual void Virt067();
	virtual void Virt068();
	virtual void Virt069();
	virtual void Virt06a();
	virtual void Virt06b();
	virtual void Virt06c();
	virtual void Virt06d();
	virtual void Virt06e();
	virtual void Virt06f();
	virtual void Virt070();
	virtual void Virt071();
	virtual void Virt072();
	virtual void Virt073();
	virtual void Virt074();
	virtual void Virt075();
	virtual void Virt076();
	virtual void Virt077();
	virtual void Virt078();
	virtual void Virt079();
	virtual void Virt07a();
	virtual void Virt07b();
	virtual void Virt07c();
	virtual void Virt07d();
	virtual void Virt07e();
	virtual void Virt07f();
	virtual void Virt080();
	virtual void Virt081();
	virtual void Virt082();
	virtual void Virt083();
	virtual void Virt084();
	virtual void Virt085();
	virtual void Virt086();
	virtual void Virt087();
	virtual void Virt088();
	virtual void Virt089();
	virtual void Virt08a();
	virtual void Virt08b();
	virtual void Virt08c();
	virtual void Virt08d();
	virtual void Virt08e();
	virtual void Virt08f();
	virtual void Virt090();
	virtual void Virt091();
	virtual void Virt092();
	virtual void Virt093();
	virtual void Virt094();
	virtual void Virt095();
	virtual void Virt096();
	virtual void Virt097();
	virtual void Virt098();
	virtual void Virt099();
	virtual void Virt09a();
	virtual void Virt09b();
	virtual void Virt09c();
	virtual void Virt09d();
	virtual void Virt09e();
	virtual void Virt09f();
	virtual void Virt0a0();
	virtual void Virt0a1();
	virtual void Virt0a2();
	virtual void Virt0a3();
	virtual void Virt0a4();
	virtual void Virt0a5();
	virtual void Virt0a6();
	virtual void Virt0a7();
	virtual void Virt0a8();
	virtual void Virt0a9();
	virtual void Virt0aa();
	virtual void Virt0ab();
	virtual void Virt0ac();
	virtual void Virt0ad();
	virtual void Virt0ae();
	virtual void Virt0af();
	virtual void Virt0b0();
	virtual void Virt0b1();
	virtual void Virt0b2();
	virtual void Virt0b3();
	virtual void Virt0b4();
	virtual void Virt0b5();
	virtual void Virt0b6();
	virtual void Virt0b7();
	virtual void Virt0b8();
	virtual void Virt0b9();
	virtual void Virt0ba();
	virtual void Virt0bb();
	virtual void Virt0bc();
	virtual void Virt0bd();
	virtual TESObjectCELL* GetParentCell();

	char _pad_08[0x18];
	BSHandleRefObject handleRef;
	char _pad_after_handle[0xb8 - 0x20 - sizeof(BSHandleRefObject)];
	TESObjectCELL* pParentCell;
};

class DoorTeleportData
{
public:
	TESWorldSpace* GetTeleportWorldSpace();

	TESObjectCELL* pTransitionCell;
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedDoor;
	char _pad_0c[0x28 - 0x0c];
	unsigned char cFlags;
};

TESWorldSpace* DoorTeleportData::GetTeleportWorldSpace()
{
	TESWorldSpace* pretworld = 0;
	NiPointer<TESObjectREFR> spdoor;
	spdoor.m_pObject = 0;

	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDoor = hLinkedDoor;
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hDoor, spdoor);

	TESObjectREFR* pDoor = spdoor.m_pObject;
	if (pDoor)
	{
		TESObjectCELL* pCell = pDoor->pParentCell;
		if (!pCell)
		{
			pCell = pDoor->GetParentCell();
		}
		if (pCell)
		{
			if ((pCell->cCellFlags & 1) == 0)
			{
				pretworld = pCell->pWorldSpace;
			}
		}

		BSHandleRefObject* pRef = &pDoor->handleRef;
		unsigned int uiNewRefCount = static_cast<unsigned int>(_InterlockedDecrement(
			reinterpret_cast<long*>(&pRef->m_uiRefCount)));
		if ((uiNewRefCount & 0x3ff) == 0)
		{
			pRef->DeleteThis();
		}
	}

	return pretworld;
}
}   // namespace f4m_1400e00d0

// @f4 0x1400e0160
namespace f4m_1400e0160 {
uint64_t FUN_1400e01a0();

uint64_t FUN_1400e0160(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_1400e01a0();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint64_t*>(arg2 + 0x10) = callResult1;
    *reinterpret_cast<uint32_t*>(arg2) = value2;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    *reinterpret_cast<uint32_t*>(arg2 + 0x4) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value7;
    return callResult1;
}
}   // namespace f4m_1400e0160

// @f4 0x1400e01a0
namespace f4m_1400e01a0 {
// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;  // 08
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& rhs) throw() : handle(rhs.handle) {}

    const uint32_t* GetBits() const { return &handle.iHandle; }

    Handle handle;
};

typedef BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESForm;

// src: PC_PDB_2019 (TESObjectREFR; only the parts used here)
class TESObjectREFR
{
public:
    TESForm* GetSpace() const throw();

    char pad00[0x20];
    BSHandleRefObject handleRef;  // 20
};

struct SmartPtr_14000ac90
{
    SmartPtr_14000ac90() throw() : pObject(0) {}

    TESObjectREFR* pObject;
};

// src: shared symbol map (BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer)
bool ResolveHandle_14000ac90(const unsigned int* phHandle, SmartPtr_14000ac90& arspObject) throw();

// src: Gamebryo NiPointer<T> (for references released through the handle ref count)
template <class T>
class NiPointer
{
public:
    // Takes over a reference the caller already holds.
    struct Adopt {};
    NiPointer(T* apObject, Adopt) throw() : ptr(apObject) {}
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// src: PC_PDB_2019 (DoorTeleportData)
struct DoorTeleportData
{
    char pad00[8];
    ObjectRefHandle linkedDoor;  // 08

    TESForm* GetTeleportSpace();
};

// src: PC_PDB_2019 0x1400e01a0
TESForm* DoorTeleportData::GetTeleportSpace()
{
    ObjectRefHandle hDoor(linkedDoor);
    SmartPtr_14000ac90 spDoor;
    ResolveHandle_14000ac90(hDoor.GetBits(), spDoor);
    NiPointer<TESObjectREFR> spRef(spDoor.pObject, NiPointer<TESObjectREFR>::Adopt());
    if (spRef)
        return spRef->GetSpace();
    return 0;
}
}   // namespace f4m_1400e01a0

// @f4 0x1400e0220
namespace f4m_1400e0220 {
// FUN_1400e0220: copies the given three floats (a point) into +0x0C.
// src: reasoned (name unknown)
struct Point3_1400e0220 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object_1400e0220 {
    uint64_t unk00;  // 00
    uint32_t unk08;  // 08
    Point3_1400e0220 point;  // 0C

    void FUN_1400e0220(const Point3_1400e0220& a_point);
};

void Object_1400e0220::FUN_1400e0220(const Point3_1400e0220& a_point)
{
    point = a_point;
}
}   // namespace f4m_1400e0220

// @f4 0x1400e0240
namespace f4m_1400e0240 {
// FUN_1400e0240: copies the given three floats (a point) into +0x18.
// src: reasoned (name unknown)
struct Point3_1400e0240 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object_1400e0240 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Point3_1400e0240 point;  // 18

    void FUN_1400e0240(const Point3_1400e0240& a_point);
};

void Object_1400e0240::FUN_1400e0240(const Point3_1400e0240& a_point)
{
    point = a_point;
}
}   // namespace f4m_1400e0240

// @f4 0x1400e0260
namespace f4m_1400e0260 {
uint64_t FUN_1400dffb0();
uint64_t FUN_1403b3220(uint64_t);
uint64_t FUN_1403b5590(uint64_t, uint32_t);
uint64_t FUN_1403b55f0(uint64_t, uint32_t);

void FUN_1400e0260(uint64_t arg1, uint64_t arg2, uint8_t arg3)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult311 = FUN_1400dffb0();
        if (!(callResult311 == 0)) {
            const uint64_t callResult471 = FUN_1403b3220(callResult311);
            if (!(callResult471 == 0)) {
                FUN_1403b5590(callResult311, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg3))));
                FUN_1403b55f0(callResult311, 0);
            }
        }
        const uint64_t value791 = *reinterpret_cast<const uint64_t*>(arg2 + 0xb8);
        if (!(value791 == 0)) {
            const uint64_t callResult941 = FUN_1403b3220(value791);
            if (!(callResult941 == 0)) {
                FUN_1403b5590(value791, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg3))));
                FUN_1403b55f0(value791, 0);
            }
        }
    }
}
}   // namespace f4m_1400e0260

// @f4 0x1400e0300
namespace f4m_1400e0300 {
class TESObjectCELL;
class TESObjectREFR;

struct NiPoint3
{
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    Handle handle;
};

enum CHUNK_ID
{
    CHUNK_XTEL = 'LETX'
};

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, unsigned int aSize);
};

class DoorTeleportData
{
public:
    void Load(TESFile* apFile);

private:
    TESObjectCELL* pTransitionCell;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedDoor;
    NiPoint3 position;
    NiPoint3 rotation;
    unsigned char cFlags;
};

extern bool DAT_1436d3fe8;

// src: PC_PDB_2019 0x1400e0300
void DoorTeleportData::Load(TESFile* apFile)
{
    if (apFile && apFile->GetTESChunk() == CHUNK_XTEL)
    {
        struct TeleportChunk
        {
            unsigned int linkedDoor;
            NiPoint3 position;
            NiPoint3 rotation;
            unsigned char flags;
            unsigned int transitionCell;
        };

        TeleportChunk data = {};
        apFile->GetChunkData(&data, sizeof(data));

        hLinkedDoor.handle.value = data.linkedDoor;
        if (DAT_1436d3fe8)
            pTransitionCell = reinterpret_cast<TESObjectCELL*>(static_cast<size_t>(data.transitionCell));
        position = data.position;
        rotation = data.rotation;
        cFlags = data.flags;
    }
}
}   // namespace f4m_1400e0300

// @f4 0x1400e03d0
namespace f4m_1400e03d0 {
class TESObjectCELL;

// src: PC_PDB_2019 0x140411410
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int value;
};

template <class Object, class Storage>
class BSPointerHandle
{
public:
    Storage handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 vtables
class BSHandleRefObject : public NiRefObject {};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

// src: RTTI and the base form type check
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
public:
    ObjectRefHandle GetHandle();

    // The intervening reference state is unresolved.
    uint64_t unmapped60;
    uint64_t unmapped68;
    uint64_t unmapped70;
    uint64_t unmapped78;
    uint64_t unmapped80;
    uint64_t unmapped88;
    uint64_t unmapped90;
    uint64_t unmapped98;
    uint64_t unmappedA0;
    uint64_t unmappedA8;
    uint64_t unmappedB0;
    uint64_t unmappedB8;
    uint64_t unmappedC0;
    uint64_t unmappedC8;
    uint64_t unmappedD0;
    uint64_t unmappedD8;
    TESForm* baseObject;
};

// src: PC_PDB_2019 0x140043ea0
class ExtraDataList
{
public:
    bool RemoveExtra(unsigned char type);
};

// src: PC_PDB_2019 vtables and localized full name
class TESFullName : public BaseFormComponent
{
public:
    BSFixedString fullName;
};

// src: RTTI and the transition cell's extra-data access
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    uint64_t unmapped30;
    uint64_t unmapped38;
    uint64_t unmapped40;
    ExtraDataList* extraList;
};

// src: reasoned names for the form types, flags, and extra-data type used here
enum
{
    kDoorFormType = 0x20,
    kPublicCellFlag = 0x10,
    kLockListExtra = 0xc5
};

extern unsigned int DAT_1438cce04; // src: invalid handle assigned before lookup
// src: fallback transform components
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

TESFile* FUN_140153690(TESForm* form, int index); // src: TESForm::GetFile
void FUN_1401549f0(unsigned int& formID, TESFile* file); // src: TESForm::AddCompileIndex
TESForm* FUN_140152c90(unsigned int formID); // src: TESForm::GetFormByNumericID

// src: PC_PDB_2019 0x1400e03d0
class DoorTeleportData
{
public:
    bool InitItem(TESForm* apOwner);

    TESObjectCELL* pTransitionCell;
    ObjectRefHandle hLinkedDoor;
    NiPoint3 position;
    NiPoint3 rotation;
    unsigned char cFlags;
};

// src: PC_PDB_2019 0x1400e03d0
bool DoorTeleportData::InitItem(TESForm* apOwner)
{
    unsigned int uitempint = hLinkedDoor.handle.value;
    hLinkedDoor.handle.value = DAT_1438cce04;

    FUN_1401549f0(uitempint, FUN_140153690(apOwner, -1));
    TESObjectREFR* linkedDoor = dynamic_cast<TESObjectREFR*>(FUN_140152c90(uitempint));
    if (!linkedDoor || !linkedDoor->baseObject)
        return false;

    switch (linkedDoor->baseObject->cFormType)
    {
    case kDoorFormType:
    {
        // Before initialization, the transition cell slot holds the saved form ID.
        const unsigned int savedCellID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pTransitionCell));
        unsigned int tempID = savedCellID;
        if (savedCellID && apOwner)
        {
            FUN_1401549f0(tempID, FUN_140153690(apOwner, -1));
            TESObjectCELL* resolvedCell = dynamic_cast<TESObjectCELL*>(FUN_140152c90(tempID));
            pTransitionCell = resolvedCell;
            // Q14: Check the cast result before testing the cell member.
            if (!resolvedCell)
                goto validateTransform;
        }

        if (TESObjectCELL* transitionCell = pTransitionCell)
        {
            transitionCell->iFormFlags |= kPublicCellFlag;
            pTransitionCell->extraList->RemoveExtra(kLockListExtra);
        }

    validateTransform:
        if (!_finite(position.x) || !_finite(position.y) || !_finite(position.z) ||
            _isnan(position.x) || _isnan(position.y) || _isnan(position.z))
        {
            position.x = DAT_145c08da0;
            position.y = DAT_145c08da4;
            position.z = DAT_145c08da8;
        }

        if (!_finite(rotation.x) || !_finite(rotation.y) || !_finite(rotation.z) ||
            _isnan(rotation.x) || _isnan(rotation.y) || _isnan(rotation.z))
        {
            rotation.x = DAT_145c08da0;
            rotation.y = DAT_145c08da4;
            rotation.z = DAT_145c08da8;
        }

        hLinkedDoor = linkedDoor->GetHandle();
        return true;
    }
    default:
        return false;
    }
}
}   // namespace f4m_1400e03d0

// @f4 0x1400e0620
namespace f4m_1400e0620 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned char u24;
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned char u24;
};



void FUN_1400e0620(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = apArg1->u8;
	apThis->u0 = apArg1->u0;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	unsigned char v0 = apArg1->u24;
	apThis->u24 = (unsigned char)v0;
}
}   // namespace f4m_1400e0620

// @f4 0x1400e06d0
namespace f4m_1400e06d0 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float x, y, z;
};

class TESObjectCELL;

// src: PC_PDB_2019
class DoorTeleportData
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    TESObjectCELL* pTransitionCell;     // 00
    ObjectRefHandle hLinkedDoor;        // 08
    NiPoint3 position;                  // 0c
    NiPoint3 rotation;                  // 18
    uint8_t cFlags;                     // 24
};

// src: PC_PDB_2019 0x1400e06d0
void DoorTeleportData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(position);
    apSaveGameBuffer->Write(rotation);
    apSaveGameBuffer->Write(cFlags);
    HandlePointer<TESObjectREFR> splinkedDoor = LookupHandle(hLinkedDoor);
    apSaveGameBuffer->SaveFormID(splinkedDoor.m_pointer, 0);
    if (splinkedDoor.m_pointer)
        splinkedDoor.m_pointer->DecRefHandle();
}
}   // namespace f4m_1400e06d0

// @f4 0x1400e0840
namespace f4m_1400e0840 {
extern void FUN_140d06e20(void* stream, void* data, unsigned int size, unsigned int alignment);
extern void FUN_140009f10(void* stream, void* reference);
// src: reasoned name; streams two three-component vectors, a flag, and a reference.
void SerializeVectorPairRecord(void* record, void* stream)
{
    char* state = static_cast<char*>(record);
    FUN_140d06e20(stream, state + 0xc, 12, 4);
    FUN_140d06e20(stream, state + 0x18, 12, 4);
    FUN_140d06e20(stream, state + 0x24, 1, 1);
    FUN_140009f10(stream, state + 8);
}
}   // namespace f4m_1400e0840

// @f4 0x1400e08c0
namespace f4m_1400e08c0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400e08c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400e08c0

// @f4 0x1400e0940
namespace f4m_1400e0940 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400e0940(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400e0940

// @f4 0x1400e09d0
namespace f4m_1400e09d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400e09d0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400e09d0

// @f4 0x1400e0a20
namespace f4m_1400e0a20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400e0a20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400e0a20

// @f4 0x1400e0aa0
namespace f4m_1400e0aa0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1400e0aa0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400e0aa0

// @f4 0x1400e0ac0
namespace f4m_1400e0ac0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1400e0ac0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400e0ac0

// @f4 0x1400e0b60
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectCELL_DEFINED")
namespace f4m_1400e0b60 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectCELL_DEFINED
#define F4_FORM_REFERENCE_TESObjectCELL_DEFINED
class TESObjectCELL : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1400e0b60(FormReference<TESObjectCELL>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESObjectCELL*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1400e0b60
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectCELL_DEFINED")

// @f4 0x1400e0bf0
namespace f4m_1400e0bf0 {
class TESObjectCELL : public TESForm {
public:
    virtual ~TESObjectCELL() {}
};

struct FormRequest {
    int formID;
};

TESForm* FUN_140152c90(int formID);

// FUN_1400e0bf0: resolve a form by id and cast it to a cell.
TESObjectCELL* FUN_1400e0bf0(void* unused, FormRequest* request) {
    TESForm* form = FUN_140152c90(request->formID);
    return dynamic_cast<TESObjectCELL*>(form);
}
}   // namespace f4m_1400e0bf0

// @f4 0x1400e0d10
namespace f4m_1400e0d10 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400e0d10(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400e0d10

// @f4 0x1400e0d60
namespace f4m_1400e0d60 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1400e0d60(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1400e0d60

// @f4 0x1400e0da0
namespace f4m_1400e0da0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400e0da0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400e0da0

// @f4 0x1400e0e10
namespace f4m_1400e0e10 {
struct Object;

struct Object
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
};


void FUN_1400e0e10(Object* apArg1)
{
    apArg1->vf23();
}
}   // namespace f4m_1400e0e10

// @f4 0x1400e0e20
namespace f4m_1400e0e20 {
extern volatile long DAT_145fff094;
extern volatile long DAT_145fff098;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

class QueuedModel {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x1400e0e20
void QueuedModel::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(2) << 48) +
        ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_1400e0e20

// @f4 0x1400e0e70
namespace f4m_1400e0e70 {
extern uint8_t DAT_142c4f558[];
extern uint8_t DAT_142c4f610[];
extern uint8_t DAT_142c54978[];
extern uint8_t DAT_142c54a40[];
void FUN_141ca8880(uint64_t, uint64_t, uint64_t, uint8_t);
void FUN_141b10d00(uint64_t);

uint64_t * FUN_1400e0e70(uint64_t *argument1,uint64_t argument2)

{
  FUN_141ca8880((uint64_t)(argument1),(uint64_t)(argument2),(uint64_t)(0),(uint8_t)(1));
  *argument1 = (uint64_t)DAT_142c4f558;
  argument1[0xc] = (uint64_t)DAT_142c4f610;
  *(uint32_t *)(argument1 + 0x11) = 0x80000000;
  FUN_141b10d00((uint64_t)(argument1 + 0x18));
  *(uint32_t *)(argument1 + 0x19) = 0xffffffff;
  *(uint32_t *)(argument1 + 0x1a) = 0xffffffff;
  *argument1 = (uint64_t)DAT_142c54978;
  argument1[0xc] = (uint64_t)DAT_142c54a40;
  return argument1;
}
}   // namespace f4m_1400e0e70

// @f4 0x1400e0ef0
namespace f4m_1400e0ef0 {
uint64_t FUN_1401376b0();

uint64_t FUN_1400e0ef0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc0);
    const uint64_t callResult1 = FUN_1401376b0();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc0);
    if (value1 >= value3) {
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0xd0) = value1;
    return callResult1;
}
}   // namespace f4m_1400e0ef0

// @f4 0x1400e0f30
namespace f4m_1400e0f30 {
struct Object;

struct Object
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
};


void FUN_1400e0f30(Object* apArg1)
{
    apArg1->vf22();
}
}   // namespace f4m_1400e0f30

// @f4 0x1400e0f40
namespace f4m_1400e0f40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58u];
    void* m60; // +0x60
    uint8_t pad68[376];
    void* m1e0; // +0x1e0
    int m1e8; // +0x1e8
    uint8_t pad1ec[0x10c];
    void* m2f8; // +0x2f8
    int32_t m300; // +0x300
    uint8_t pad304[0x4];
    int m308; // +0x308
    uint8_t pad30c[0x4];
    void* m310; // +0x310
    void* m318; // +0x318
    int m320; // +0x320
    unsigned short m324; // +0x324
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char DAT_142c54a68[];
extern uint8_t DAT_142c54b50[];
void FUN_1400e0e70(void*, uint32_t) throw();
void* FUN_1400e0f40(Object* apArg1, Object2* apArg2, int32_t apArg3)
{
    FUN_1400e0e70(apArg1, apArg3);
    apArg1->m0 = DAT_142c54a68;
    apArg1->m60 = DAT_142c54b50;
    (&apArg1->m1e0)[0] = 0;
    apArg1->m1e8 = 0;
    (&apArg1->m2f8)[0] = 0;
    (&apArg1->m300)[0] = 0;
    apArg1->m308 = (&apArg2->m0)[0];
    apArg1->m310 = 0;
    apArg1->m318 = 0;
    (&apArg1->m320)[0] = 0x1;
    (&apArg1->m324)[0] = 0;
    return apArg1;
}
}   // namespace f4m_1400e0f40

// @f4 0x1400e0fd0
namespace f4m_1400e0fd0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};
struct vc2 {
    virtual void s0(int);
};
struct vc3 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char DAT_142c4fc68[];
extern unsigned char DAT_142c4fd20[];
extern unsigned char DAT_142c54a68[];
extern unsigned char DAT_142c54b50[];
void FUN_14000ac90(__int64, __int64);
void FUN_1407fe9f0(__int64, __int64, __int64, int, int);
unsigned char FUN_14081cdb0(__int64);
void FUN_14081e2e0(__int64);
void FUN_141c8e4a0(__int64);

void FUN_1400e0fd0(__int64 a0)
{
    {
    struct { __int64 q[100]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned int v1011;
    __int64 v1012;
    int v_lh0;
    __int64 v_lh2;
    __int64 v1026;
    unsigned int v1027;
    __int64 v1028;
    unsigned char v1033;
    __int64 v1042;
    unsigned int v1043;
    __int64 v1044;
    __int64 v1045;
    __int64 v1059;
    __int64 v1060;
    unsigned int v1061;
    unsigned int v1063;
    __int64 v1064;
    __int64 v1078;
    __int64 v1092;
    unsigned int v1093;
    unsigned int v1095;
    __int64 v1096;
    __int64 v1110;
    unsigned int v1111;
    __int64 v1112;
    unsigned int v1113;
    __int64 v1127;
    __int64 v1128;
    __int64 v1142;
    __int64 t13;
    unsigned int t15;
    __int64 t20;
    unsigned int t22;
    __int64 t26;
    int t28;
    __int64 t33;
    int t35;
    v1006 = (__int64)((__int64)DAT_142c54a68);
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((__int64)&v_lh2);
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1006);
    v1009 = (__int64)((__int64)DAT_142c54b50);
    v1010 = (unsigned int)((unsigned int)0);
    *(__int64*)((char*)((__int64)(a0)) + 96) = (__int64)(v1009);
    v1011 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 776));
    v1012 = (__int64)((__int64)&v_lh0);
    v_lh0 = (int)(v1011);
    v_lh2 = (__int64)(v1010);
    FUN_14000ac90((__int64)(v1012), (__int64)(v1008));
    v1026 = (__int64)(v_lh2);
    v1027 = (unsigned int)((int)(-1));
    if (v1026 != (__int64)0) {
        if ((__int64)*(__int64*)((char*)(v1026) + 240) == v1010) {
            v1028 = (__int64)(v1026 + (__int64)72);
            v1033 = (unsigned char)FUN_14081cdb0((__int64)(v1028));
            if (v1033 != (unsigned char)0) {
                v1042 = (__int64)(v1007 + (__int64)216);
                v1043 = (unsigned int)((unsigned int)(v1010) + (unsigned int)2);
                v1044 = (__int64)((__int64)&v_lh2);
                v1045 = (__int64)((__int64)&lframe);
                FUN_1407fe9f0((__int64)(v1045), (__int64)(v1044), (__int64)(v1042), (int)((int)(v1043)), (int)((int)3));
                v1059 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 792));
                if (v1059 != (__int64)0) {
                    v1060 = (__int64)(v1059 + (__int64)32);
                    v1061 = (unsigned int)(v1027);
                    t13 = (__int64)((__int64)&*(int*)((char*)(v1060) + 8));
                    v1063 = (int)_InterlockedDecrement((long*)(t13));
                    t15 = (unsigned int)(v1063 & (unsigned int)1023);
                    if (t15 == (unsigned int)0) {
                        v1064 = (__int64)(*(__int64*)((char*)(v1060)));
                        ((vc0*)(v1060))->s1();
                    }
                }
                v1078 = (__int64)((__int64)&lframe);
                FUN_14081e2e0((__int64)(v1078));
            }
            v1026 = (__int64)(v_lh2);
        }
        if (v1026 != (__int64)0) {
            v1092 = (__int64)(v1026 + (__int64)32);
            v1093 = (unsigned int)(v1027);
            t20 = (__int64)((__int64)&*(int*)((char*)(v1092) + 8));
            v1095 = (int)_InterlockedDecrement((long*)(t20));
            t22 = (unsigned int)(v1095 & (unsigned int)1023);
            if (t22 == (unsigned int)0) {
                v1096 = (__int64)(*(__int64*)((char*)(v1092)));
                ((vc1*)(v1092))->s1();
            }
        }
    }
    v1110 = (__int64)(*(__int64*)((char*)(v1007) + 792));
    v1111 = (unsigned int)((int)1);
    if (v1110 != (__int64)0) {
        t26 = (__int64)((__int64)&*(int*)((char*)(v1110) + 48));
        t28 = (int)_InterlockedDecrement((long*)(t26));
        if (t28 == (int)0) {
            v1112 = (__int64)(*(__int64*)((char*)(v1110)));
            v1113 = (unsigned int)(v1111);
            ((vc2*)(v1110))->s0((int)((int)(v1113)));
        }
    }
    v1127 = (__int64)(*(__int64*)((char*)(v1007) + 784));
    if (v1127 != (__int64)0) {
        t33 = (__int64)((__int64)&*(int*)((char*)(v1127) + 8));
        t35 = (int)_InterlockedDecrement((long*)(t33));
        if (t35 == (int)0) {
            v1128 = (__int64)(*(__int64*)((char*)(v1127)));
            ((vc3*)(v1127))->s1();
        }
    }
    v1142 = (__int64)(v1007 + (__int64)1040);
    do {
        v1142 = (__int64)(v1142 + (__int64)(-280));
        if ((__int64)*(__int64*)((char*)(v1142)) != v1010) {
            *(__int64*)((char*)(v1142)) = (__int64)(v1010);
        }
        v1111 = (unsigned int)(v1111 - (unsigned int)1);
    } while ((int)(v1111) >= (int)0);
    }
    *(__int64*)((char*)(a0)) = (__int64)DAT_142c4fc68;
    *(__int64*)((char*)(a0) + 96) = (__int64)DAT_142c4fd20;
    FUN_141c8e4a0(a0);
}
}   // namespace f4m_1400e0fd0
