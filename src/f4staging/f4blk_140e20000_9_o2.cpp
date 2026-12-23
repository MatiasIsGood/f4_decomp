// src/f4staging/f4blk_140e20000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140e29120
namespace f4m_140e29120 {
struct Object;

struct Object
{
	char pad00[0x48];
	float f48;
	unsigned int u4c;
	unsigned int u50;
};

extern float DAT_145ac73e4;
extern unsigned int DAT_145ac73ec;
extern signed char DAT_145ac73e1;
extern unsigned int DAT_145ac73e8;

void FUN_140e29120(Object* apThis)
{
	float v0 = DAT_145ac73e4;
	apThis->u4c = 0;
	apThis->f48 = v0;
	unsigned int v1 = DAT_145ac73e1;
	apThis->u50 = (((DAT_145ac73ec << 4) | DAT_145ac73e8) << 9) | v1;
}
}   // namespace f4m_140e29120

// @f4 0x140e29160
namespace f4m_140e29160 {
struct Object;
struct Type1_20;
struct Glob_143797790;
struct Elem3_0;

struct Object
{
	char pad00[0x20];
	Type1_20* p20;
	char pad28[0xc];
	unsigned int u34;
};

struct Type1_20
{
	char pad00[0xc0];
	int uc0;
};

struct Glob_143797790
{
	Elem3_0* a0[1];
};

struct Elem3_0
{
	unsigned int a0[1];
};

extern Glob_143797790 DAT_143797790;
unsigned __int64 FUN_140e72b90();
unsigned int FUN_140e72cd0(Object*);

unsigned char FUN_140e29160(Object* apThis)
{
	Type1_20* v0 = (Type1_20*)apThis->p20;
	Elem3_0* v4;
	v4 = (Elem3_0*)v0;
	if (v0)
	{
	int v1 = v0->uc0;
	unsigned __int64 r0 = FUN_140e72b90();
	unsigned int v2;
	if (r0)
	{
	unsigned int r1 = FUN_140e72cd0(apThis);
	v2 = (unsigned int)r1;
	}
	else
	{
	v2 = apThis->u34;
	}
	Elem3_0* v3 = (Elem3_0*)DAT_143797790.a0[v1];
	if (v3->a0[(int)v2] == 1)
	{
	return 1;
	}
	v4 = (Elem3_0*)v3;
	}
	return 0;
}
}   // namespace f4m_140e29160

// @f4 0x140e291d0
namespace f4m_140e291d0 {
struct FloatState
{
    uint8_t unknown000[0x48];
    float unknown048;
    float unknown04c;
};

void FUN_140e291d0(FloatState* object, float value, uint8_t flag)
{
    if (flag)
    {
        object->unknown04c = 0.0f;
        object->unknown048 = value;
    }
    else
    {
        float delta = value - object->unknown048;
        object->unknown048 = value;
        object->unknown04c = delta + object->unknown04c;
    }
}
}   // namespace f4m_140e291d0

// @f4 0x140e29200
namespace f4m_140e29200 {
struct Self140e29200 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40; void* f48;
    unsigned int value;
};

// src: reasoned — 9-bit field read at offset 0x50
unsigned int FUN_140e29200(Self140e29200* self)
{
    return self->value & 0x1ff;
}
}   // namespace f4m_140e29200

// @f4 0x140e29210
namespace f4m_140e29210 {
// An object with packed flags at +0x50.  src: reasoned name
struct Flags {
    char unknown000[0x50];
    uint32_t bits;

    uint32_t FUN_140e29210() const;
};

// The 4-bit field at bit 9.
uint32_t Flags::FUN_140e29210() const
{
    return (bits >> 9) & 15;
}
}   // namespace f4m_140e29210

// @f4 0x140e29220
namespace f4m_140e29220 {
// An object with packed flags at +0x50.  src: reasoned name
struct Flags {
    char unknown000[0x50];
    uint32_t bits;

    uint32_t FUN_140e29220() const;
};

// The 14-bit field at bit 13.
uint32_t Flags::FUN_140e29220() const
{
    return (bits >> 13) & 16383;
}
}   // namespace f4m_140e29220

// @f4 0x140e29240
namespace f4m_140e29240 {
// Reasoned: writes a value through an optional pointer.
struct FUN_140e29240_Slot
{
    uint32_t* target;
    void FUN_140e29240(uint32_t value);
};

void FUN_140e29240_Slot::FUN_140e29240(uint32_t value)
{
    if (target)
        *target = value;
}
}   // namespace f4m_140e29240

// @f4 0x140e29260
namespace f4m_140e29260 {
// Reasoned: the value behind an optional pointer, or 0.
struct FUN_140e29260_Slot
{
    uint32_t* source;
    uint32_t FUN_140e29260() const;
};

uint32_t FUN_140e29260_Slot::FUN_140e29260() const
{
    return source ? *source : 0;
}
}   // namespace f4m_140e29260

// @f4 0x140e29280
namespace f4m_140e29280 {
struct Reference_140e29280
{
    uint8_t unk00[0x28];   
    uint32_t handleBits;   
};

struct Object_140e29280
{
    uint8_t unk00[0x20];   
    void* unk20;           
    uint8_t unk28[0x98];   
    uint32_t firstHandle;  
    uint32_t secondHandle; 
};

extern uint32_t DAT_1438cce04;

void FUN_14000a8a0(uint32_t* handle, Reference_140e29280* reference);
Reference_140e29280* FUN_140e2ce60(Object_140e29280* object, void* arg, void* ptr, uint8_t flag);

Reference_140e29280* FUN_140e29280(Object_140e29280* object, void* arg, uint8_t flag)
{
    void* ptr = object->unk20;
    if (ptr)
    {
        Reference_140e29280* reference = FUN_140e2ce60(object, arg, ptr, flag);
        if (!flag)
        {
            uint32_t handle;
            if (reference && (reference->handleBits & 0x3ff) == 0)
                handle = DAT_1438cce04;
            else
            {
                uint32_t resolved;
                FUN_14000a8a0(&resolved, reference);
                handle = resolved;
            }
            object->firstHandle = handle;
            return reference;
        }
        else
        {
            uint32_t handle;
            if (reference && (reference->handleBits & 0x3ff) == 0)
                handle = DAT_1438cce04;
            else
            {
                uint32_t resolved;
                FUN_14000a8a0(&resolved, reference);
                handle = resolved;
            }
            object->secondHandle = handle;
            return reference;
        }
    }
    return 0;
}
}   // namespace f4m_140e29280

// @f4 0x140e296f0
namespace f4m_140e296f0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) throw() {
        m_pObject = pObject;
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& ptr) throw() {
        m_pObject = ptr.m_pObject;
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() throw() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int N, int M>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

class HandleManager;

template <class T, class H>
class BSPointerHandle;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    // The lookup only fills the smart pointer it is handed; it does not keep that pointer's address.
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out) throw();
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out) throw();
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { handle.uiHandle = other.handle.uiHandle; }

    H handle;
};

template <class T, class M>
class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle) throw() {
        BSPointerHandleManagerInterface<T, M>::GetSmartPointer(handle, *this);
    }
};

class TESObjectREFR;
class TESPackage;
class Actor;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class ExtraDataList {
public:
    TESPackage* GetPackageExtra() const throw();
    int GetPackageExtraIndex() throw();
    ObjectRefHandle GetPackageExtraTarget() throw();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void* unk30[20];
    NiPoint3 kLocation;
    uint32_t unkDC;
    void* unkE0[4];
    ExtraDataList* pExtraList;

    const NiPoint3& GetPackageStartLocationCoord() throw();
    Actor* AsActor() { return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : 0; }
};

class Actor : public TESObjectREFR {
public:
    TESPackage* GetCurrentPackage() const throw();
};

class AIProcess;

class PackageTarget {
    friend class AIProcess;
    ObjectRefHandle GetTargReference() const throw();
};

class TESPackage {
public:
    void* unk00[4];
    uint32_t unk20;
    uint8_t cPackType;
    uint8_t unk25[5];
    uint8_t cFlags2A;
    void* unk30;
    void* pLocation;
    PackageTarget* pTarget;
    void* unk48[15];
    int eProcedureType;

    bool IsInterruptPackage() throw();
    const NiPoint3 GetLocationCoord(Actor* apActor) throw();
};

extern const NiPoint3 DAT_145c08da0;
extern int* DAT_143797790[];

class AIProcess {
public:
    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
    void* unk18;
    TESPackage* pPackage;
    uint32_t unk28[3];
    int iProcedureIndex;
    void* unk38[16];
    uint32_t hFollowTarget;
    ObjectRefHandle hTarget;
    ObjectRefHandle hGenericLocation;

    ObjectRefHandle GetGenericLocation() const { return hGenericLocation; }
    int GetRunOnceProcedureIndex() const throw();
    NiPoint3 GetCurrentDestinationCoordinate(Actor* apActor, bool abInterrupt);
};

TESPackage* FUN_140e72b90(AIProcess* apProcess) throw();

static_assert(offsetof(TESObjectREFR, kLocation) == 0xd0, "");
static_assert(offsetof(TESObjectREFR, pExtraList) == 0x100, "");
static_assert(offsetof(TESPackage, cPackType) == 0x24, "");
static_assert(offsetof(TESPackage, cFlags2A) == 0x2a, "");
static_assert(offsetof(TESPackage, pLocation) == 0x38, "");
static_assert(offsetof(TESPackage, eProcedureType) == 0xc0, "");
static_assert(offsetof(AIProcess, iProcedureIndex) == 0x34, "");
static_assert(offsetof(AIProcess, hTarget) == 0xbc, "");

// src: PC_PDB_2019 0x140e296f0
NiPoint3 AIProcess::GetCurrentDestinationCoordinate(Actor* apActor, bool abInterrupt)
{
    NiPoint3 result = DAT_145c08da0;
    TESPackage* pPkg = pPackage;

    NiPointer<TESObjectREFR> sptargref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptargref);
    NiPointer<TESObjectREFR> sptarget(sptargref);

    BSPointerHandleSmartPointer<TESObjectREFR, HandleManager> spgenicloc(GetGenericLocation());

    int procIdx;
    if (FUN_140e72b90(this)) {
        procIdx = GetRunOnceProcedureIndex();
    } else {
        procIdx = iProcedureIndex;
    }

    if (!abInterrupt && pPkg && pPkg->IsInterruptPackage()) {
        pPkg = apActor->pExtraList->GetPackageExtra();
        procIdx = apActor->pExtraList->GetPackageExtraIndex();
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
            apActor->pExtraList->GetPackageExtraTarget(), sptarget);
    }

    if (!pPkg) {
        return NiPoint3(result.x, result.y, result.z);
    }
    if (pPkg->eProcedureType == -1) {
        return NiPoint3(result.x, result.y, result.z);
    }
    switch (DAT_143797790[pPkg->eProcedureType][procIdx]) {
    case 26:
        result = apActor->kLocation;
        if (sptarget && sptarget->AsActor()) {
            NiPointer<Actor> spActor(static_cast<Actor*>(sptarget.m_pObject));
            TESPackage* pTargPkg = spActor->GetCurrentPackage();
            if (pTargPkg) {
                result = pTargPkg->GetLocationCoord(spActor);
            }
        }
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 12:
    case 13:
    case 14:
    case 27:
    case 29:
    case 41:
    case 43:
    case 49:
        if (pPkg->pLocation) {
            result = pPkg->GetLocationCoord(apActor);
        } else {
            result = apActor->kLocation;
        }
        break;
    case 46:
        if ((((uint8_t)~(uint8_t)(pPkg->cFlags2A >> 2)) & 1) && pPkg->pLocation) {
            result = pPkg->GetLocationCoord(apActor);
        } else if (pPkg->pTarget) {
            BSPointerHandleSmartPointer<TESObjectREFR, HandleManager> ptarg(pPkg->pTarget->GetTargReference());
            if (ptarg) {
                result = ptarg->kLocation;
            } else {
                result = apActor->kLocation;
            }
        }
        break;
    case 55:
        if (!abInterrupt && pPkg->cPackType == 6) {
            if (pPkg->pLocation) {
                result = pPkg->GetLocationCoord(apActor);
            } else {
                result = apActor->GetPackageStartLocationCoord();
            }
        } else if (sptarget) {
            result.z = sptarget->kLocation.z;
            result.y = sptarget->kLocation.y;
            result.x = sptarget->kLocation.x;
        } else {
            result.z = apActor->kLocation.z;
            result.y = apActor->kLocation.y;
            result.x = apActor->kLocation.x;
        }
        break;
    default:
        break;
    }

    return NiPoint3(result.x, result.y, result.z);
}
}   // namespace f4m_140e296f0

// @f4 0x140e29e60
namespace f4m_140e29e60 {
// addr: 0x140e29e60
// src: public symbol name, PC_PDB_2019 0x140e29e60 (AIProcess::GetCurrentDestinationRadius)

class Actor;

class TESPackage_140e29e60
{
public:
    float FUN_14071e690(Actor* apActor, bool abFlag);
    float FUN_14071e7e0(Actor* apActor, bool abFlag);

    char pad00[0x38];
    void* pLocation;
    void* pTarget;
    char pad48[0x78];
    int iType;
};

extern const float DAT_142c4cfe4;

class AIProcess_140e29e60
{
public:
    float FUN_140e29e60(Actor* apActor);
    void* FUN_140e72b90();
    int FUN_140e72cd0() const;

    char pad00[0x20];
    TESPackage_140e29e60* pCurrentPackage;
    char pad28[0xc];
    int iProcedureIndex;
};

extern int* DAT_143797790[];

float AIProcess_140e29e60::FUN_140e29e60(Actor* apActor)
{
    float fRadius = DAT_142c4cfe4;
    TESPackage_140e29e60* pPackage = pCurrentPackage;
    if (pPackage)
    {
        int iType = pPackage->iType;
        int iIndex;
        if (FUN_140e72b90())
            iIndex = FUN_140e72cd0();
        else
            iIndex = iProcedureIndex;
        switch (DAT_143797790[iType][iIndex])
        {
        case 0:
        case 49:
            if (pCurrentPackage->pLocation)
                fRadius = pCurrentPackage->FUN_14071e690(apActor, false);
            break;
        case 1:
        case 2:
        case 3:
        case 6:
        case 7:
        case 8:
        case 12:
        case 13:
        case 14:
        case 29:
            if (pCurrentPackage->pTarget)
                fRadius = pCurrentPackage->FUN_14071e7e0(apActor, false);
            break;
        default:
            break;
        }
    }
    return fRadius;
}
}   // namespace f4m_140e29e60

// @f4 0x140e29f70
namespace f4m_140e29f70 {
struct Object_140e29f70
{
    uint8_t FUN_140e29f70() const;

    uint8_t unk00[0xE1];
    uint8_t value; // 0xE1
};

// Returns the field at 0xE1.
uint8_t Object_140e29f70::FUN_140e29f70() const
{
    return value;
}
}   // namespace f4m_140e29f70

// @f4 0x140e29f80
namespace f4m_140e29f80 {
struct Obj {
    char m_pad[0xe1];
    unsigned char m_value;
};

void FUN_140e29f80(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140e29f80
