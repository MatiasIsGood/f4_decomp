// src/f4staging/f4blk_141210000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141210040
namespace f4m_141210040 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d7e258, the vtable this teardown installs).
extern const void* DAT_142d7e258;

// A combat path (shared covered path, Standard request, Location destination): the shared-path base part (torn down by FUN_140862cd0)
// up to +0xd0, then the request's reference-counted pointer.
struct CombatPathStandardLocation10040
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;  // 98-CF
	NiPointer<DeletedRefObject> m_request;  // D0

	void FUN_141210040();
	void FUN_1411d9840();
	void FUN_140862cd0();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0xd0, then the base part's teardown.
void CombatPathStandardLocation10040::FUN_141210040()
{
	m_vtable = &DAT_142d7e258;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_request.Release();
	FUN_140862cd0();
}
}   // namespace f4m_141210040

// @f4 0x141210090
namespace f4m_141210090 {
// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const DAT_142d7e688[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0xd0)
extern const void* const DAT_142d7e780[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef* path);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef_Destructor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef* path)
{
    path->vtable = DAT_142d7e688;
    path->destinationVtable = DAT_142d7e780;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862cd0(path);
}
}   // namespace f4m_141210090

// @f4 0x141210140
namespace f4m_141210140 {
struct Object;
class Type1_d0;

#pragma pack(push, 1)
struct Object
{
	void** pVtable;
	char pad08[0xc];
	unsigned int u14;
	char pad18[0xb8];
	Type1_d0* pd0;
	BSTArrayHeapAllocator kd8;
	unsigned int ue8;
	char padec[0x4];
	BSTArrayHeapAllocator kf0;
	unsigned int u100;
};
#pragma pack(pop)

class Type1_d0
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern void* DAT_142d7f718[];
void FUN_1411d9840();
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_140862cd0(Object*);

void FUN_141210140(Object* apThis)
{
	apThis->pVtable = DAT_142d7f718;
	if ((apThis->u14 - 1) <= 3)
	{
	FUN_1411d9840();
	}
	if (apThis->kf0.data)
	{
	apThis->kf0.Deallocate();
	apThis->u100 = 0;
	}
	FUN_141b10fc0(&apThis->u100);
	FUN_141b11250(&apThis->kf0);
	if (apThis->kd8.data)
	{
	apThis->kd8.Deallocate();
	apThis->ue8 = 0;
	}
	FUN_141b10fc0(&apThis->ue8);
	FUN_141b11250(&apThis->kd8);
	Type1_d0* v0 = apThis->pd0;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	FUN_140862cd0(apThis);
}
}   // namespace f4m_141210140

// @f4 0x141210210
namespace f4m_141210210 {
struct Object;
class Type1_120;

#pragma pack(push, 1)
struct Object
{
	void** pVtable;
	char pad08[0xc];
	unsigned int u14;
	char pad18[0xb8];
	void** pVtabled0;
	char padd8[0x30];
	BSTArrayHeapAllocator k108;
	unsigned int u118;
	char pad11c[0x4];
	Type1_120* p120;
	BSTArrayHeapAllocator k128;
	unsigned int u138;
};
#pragma pack(pop)

class Type1_120
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern void* DAT_142d7fb48[];
extern void* DAT_142d7fc40[];
void FUN_1411d9840();
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_140862cd0(Object*);

void FUN_141210210(Object* apThis)
{
	apThis->pVtable = DAT_142d7fb48;
	apThis->pVtabled0 = DAT_142d7fc40;
	if ((apThis->u14 - 1) <= 3)
	{
	FUN_1411d9840();
	}
	if (apThis->k108.data)
	{
	apThis->k108.Deallocate();
	apThis->u118 = 0;
	}
	FUN_141b10fc0(&apThis->u118);
	FUN_141b11250(&apThis->k108);
	if (apThis->k128.data)
	{
	apThis->k128.Deallocate();
	apThis->u138 = 0;
	}
	FUN_141b10fc0(&apThis->u138);
	FUN_141b11250(&apThis->k128);
	Type1_120* v0 = apThis->p120;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	FUN_140862cd0(apThis);
}
}   // namespace f4m_141210210

// @f4 0x1412102f0
namespace f4m_1412102f0 {
// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x40];
    CombatPathRefObject* sharede0;
    char requeste8[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6B@
extern const void* const DAT_142d82398[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6BCombatPathDestinationFollowActor@@@ (offset 0x98)
extern const void* const DAT_142d82490[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);
void FUN_141211b30(void* request);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);

// src: RTTI (destructor of the CombatPathT above; its scalar deleting destructor is slot 0)
void CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor_Destructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path)
{
    path->vtable = DAT_142d82398;
    path->destinationVtable = DAT_142d82490;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_141211b30(path->requeste8);
    if (CombatPathRefObject* shared = path->sharede0) {
        if (_InterlockedDecrement(&shared->refCount) == 0)
            delete shared;
    }
    FUN_140862e70(path);
}
}   // namespace f4m_1412102f0

// @f4 0x141210360
namespace f4m_141210360 {
// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d80eb8[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const DAT_142d80fb0[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor* path);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor_Destructor(CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor* path)
{
    path->vtable = DAT_142d80eb8;
    path->destinationVtable = DAT_142d80fb0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
}
}   // namespace f4m_141210360

// @f4 0x1412103c0
namespace f4m_1412103c0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d80658, the vtable this teardown installs).
extern const void* DAT_142d80658;

// A combat path (shared path, Flight request, Location destination): the shared-path base part (torn down by FUN_140862e70)
// up to +0x98, then the request's reference-counted pointer.
struct CombatPathFlightLocation103c0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<DeletedRefObject> m_request;  // 98

	void FUN_1412103c0();
	void FUN_1411d9840();
	void FUN_140862e70();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0x98, then the base part's teardown.
void CombatPathFlightLocation103c0::FUN_1412103c0()
{
	m_vtable = &DAT_142d80658;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_request.Release();
	FUN_140862e70();
}
}   // namespace f4m_1412103c0

// @f4 0x141210410
namespace f4m_141210410 {
// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const DAT_142d80a78[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x98)
extern const void* const DAT_142d80b70[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef* path);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef_Destructor(CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef* path)
{
    path->vtable = DAT_142d80a78;
    path->destinationVtable = DAT_142d80b70;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
}
}   // namespace f4m_141210410

// @f4 0x141210470
namespace f4m_141210470 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d81ed8, the vtable this teardown installs).
extern const void* DAT_142d81ed8;

// A combat path (shared path, FlyingAttack request, None destination): the shared-path base part (torn down by FUN_140862e70)
// up to +0x98, then the request's reference-counted pointer.
struct CombatPathFlyingAttackNone10470
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<DeletedRefObject> m_request;  // 98

	void FUN_141210470();
	void FUN_1411d9840();
	void FUN_140862e70();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0x98, then the base part's teardown.
void CombatPathFlyingAttackNone10470::FUN_141210470()
{
	m_vtable = &DAT_142d81ed8;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_request.Release();
	FUN_140862e70();
}
}   // namespace f4m_141210470

// @f4 0x1412104c0
namespace f4m_1412104c0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The Hover request's array (an array of 0x50-byte elements; the stand-in holds only its data pointer); its teardown is FUN_1407945b0.
struct HoverPointArray
{
	uint64_t unk00;  // 00

	void FUN_1407945b0();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d81ad8, the vtable this teardown installs).
extern const void* DAT_142d81ad8;

// A combat path (shared path, Hover request, None destination): the shared-path base part (torn down by FUN_140862e70)
// up to +0x98, then the request's reference-counted pointer and the member at +0xa0.
struct CombatPathHoverNone104c0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<DeletedRefObject> m_request;  // 98
	HoverPointArray m_member;  // A0

	void FUN_1412104c0();
	void FUN_1411d9840();
	void FUN_140862e70();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the member at +0xa0,
// releases the pointer at +0x98, then the base part's teardown.
void CombatPathHoverNone104c0::FUN_1412104c0()
{
	m_vtable = &DAT_142d81ad8;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_member.FUN_1407945b0();
	m_request.Release();
	FUN_140862e70();
}
}   // namespace f4m_1412104c0

// @f4 0x141210520
namespace f4m_141210520 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d816d8, the vtable this teardown installs).
extern const void* DAT_142d816d8;

// A combat path (shared path, Landing request, Location destination): the shared-path base part (torn down by FUN_140862e70)
// up to +0x98, then the request's reference-counted pointer.
struct CombatPathLandingLocation10520
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<DeletedRefObject> m_request;  // 98

	void FUN_141210520();
	void FUN_1411d9840();
	void FUN_140862e70();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0x98, then the base part's teardown.
void CombatPathLandingLocation10520::FUN_141210520()
{
	m_vtable = &DAT_142d816d8;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_request.Release();
	FUN_140862e70();
}
}   // namespace f4m_141210520

// @f4 0x141210570
namespace f4m_141210570 {
struct Object;
class Type1_98;

struct Object
{
	void** pVtable;
	char pad08[0xc];
	unsigned int u14;
	char pad18[0x80];
	Type1_98* p98;
	BSTArrayHeapAllocator ka0;
	unsigned int ub0;
};

class Type1_98
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern void* DAT_142d7edd8[];
void FUN_1411d9840();
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_140862e70(Object*);

void FUN_141210570(Object* apThis)
{
	apThis->pVtable = DAT_142d7edd8;
	if ((apThis->u14 - 1) <= 3)
	{
	FUN_1411d9840();
	}
	if (apThis->ka0.data)
	{
	apThis->ka0.Deallocate();
	apThis->ub0 = 0;
	}
	FUN_141b10fc0(&apThis->ub0);
	FUN_141b11250(&apThis->ka0);
	Type1_98* v0 = apThis->p98;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	FUN_140862e70(apThis);
}
}   // namespace f4m_141210570

// @f4 0x141210600
namespace f4m_141210600 {
extern const unsigned char DAT_142d7f1f8[];
extern const unsigned char DAT_142d7f2f0[];

struct CombatPathT;

// CombatSharedPathT<CombatPath>::~CombatSharedPathT  // src: PDB 1.10.155
extern __int64 FUN_140862e70(__int64);
// CombatPath::Fail  // src: PDB 1.10.155
extern void FUN_1411d9840(CombatPathT* self);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
extern void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PDB 1.10.155
extern void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSIntrusiveRefCounted: intrusive count at +8  // src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    virtual ~BSIntrusiveRefCounted() {}
    long uiRefCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestMultiGoal,CombatPathDestinationRefs>  // src: PDB 1.10.155
struct CombatPathT
{
    const unsigned char* vftable_MultiGoal; // +0x00
    char pad08[0x14 - 0x08];
    unsigned int eState;                    // +0x14
    char pad18[0x98 - 0x18];
    const unsigned char* vftable_DestRefs;  // +0x98
    char padA0[0xd0 - 0xa0];
    BSTArrayHeapAllocator ReferenceArray_allocator; // +0xd0: data, capacity
    BSTArrayBase ReferenceArray_base;               // +0xe0: size
    char padE4[0xe8 - 0xe4];
    BSIntrusiveRefCounted* spRequest;               // +0xe8
};

// CombatPathT<...>::~CombatPathT  // src: PDB 1.10.155
void FUN_141210600(CombatPathT* this_)
{
    this_->vftable_MultiGoal = DAT_142d7f1f8;
    this_->vftable_DestRefs = DAT_142d7f2f0;

    if ((unsigned int)(this_->eState - 1) <= 3)
        FUN_1411d9840(this_);

    if (this_->ReferenceArray_allocator.data != nullptr)
    {
        this_->ReferenceArray_allocator.Deallocate();
        this_->ReferenceArray_base.size = 0;
    }
    FUN_141b10fc0(&this_->ReferenceArray_base);
    FUN_141b11250(&this_->ReferenceArray_allocator);

    BSIntrusiveRefCounted* request = this_->spRequest;
    if (request != nullptr && _InterlockedDecrement(&request->uiRefCount) == 0)
        delete request;

    FUN_140862e70((__int64)this_);
}
}   // namespace f4m_141210600

// @f4 0x1412106a0
namespace f4m_1412106a0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d812d8, the vtable this teardown installs).
extern const void* DAT_142d812d8;

// A combat path (shared path, Orbit request, Location destination): the shared-path base part (torn down by FUN_140862e70)
// up to +0x98, then the request's reference-counted pointer.
struct CombatPathOrbitLocation106a0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<DeletedRefObject> m_request;  // 98

	void FUN_1412106a0();
	void FUN_1411d9840();
	void FUN_140862e70();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0x98, then the base part's teardown.
void CombatPathOrbitLocation106a0::FUN_1412106a0()
{
	m_vtable = &DAT_142d812d8;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_request.Release();
	FUN_140862e70();
}
}   // namespace f4m_1412106a0

// @f4 0x1412106f0
namespace f4m_1412106f0 {
class SharedRotatePathToLocation;

class RotatePathResource {
public:
    virtual ~RotatePathResource();

    volatile long referenceCount;
};

extern const void* const DAT_142d80258[];

void FUN_1411d9840(SharedRotatePathToLocation* path);
void FUN_140862e70(SharedRotatePathToLocation* path);

// src: RTTI (the derived path dispatch table) and the release of its resource before base destruction.
void DestroySharedRotatePathToLocation(SharedRotatePathToLocation* path)
{
    unsigned char* storage = reinterpret_cast<unsigned char*>(path);
    *reinterpret_cast<const void* const**>(storage) = DAT_142d80258;

    const uint32_t state = *reinterpret_cast<const uint32_t*>(storage + 0x14);
    if (state - 1 <= 3) {
        FUN_1411d9840(path);
    }

    RotatePathResource* resource = *reinterpret_cast<RotatePathResource**>(storage + 0x98);
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        delete resource;
    }
    FUN_140862e70(path);
}
}   // namespace f4m_1412106f0

// @f4 0x141210740
namespace f4m_141210740 {
// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d7e9b8[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const DAT_142d7eab0[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor* path);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor_Destructor(CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor* path)
{
    path->vtable = DAT_142d7e9b8;
    path->destinationVtable = DAT_142d7eab0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
}
}   // namespace f4m_141210740

// @f4 0x1412107a0
namespace f4m_1412107a0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d7e158, the vtable this teardown installs).
extern const void* DAT_142d7e158;

// A combat path (shared path, Standard request, Location destination): the shared-path base part (torn down by FUN_140862e70)
// up to +0x98, then the request's reference-counted pointer.
struct CombatPathStandardLocation107a0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<DeletedRefObject> m_request;  // 98

	void FUN_1412107a0();
	void FUN_1411d9840();
	void FUN_140862e70();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0x98, then the base part's teardown.
void CombatPathStandardLocation107a0::FUN_1412107a0()
{
	m_vtable = &DAT_142d7e158;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_request.Release();
	FUN_140862e70();
}
}   // namespace f4m_1412107a0

// @f4 0x1412107f0
namespace f4m_1412107f0 {
// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const DAT_142d7e578[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x98)
extern const void* const DAT_142d7e670[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef* path);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef_Destructor(CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef* path)
{
    path->vtable = DAT_142d7e578;
    path->destinationVtable = DAT_142d7e670;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
}
}   // namespace f4m_1412107f0

// @f4 0x141210850
namespace f4m_141210850 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d7fe58, the vtable this teardown installs).
extern const void* DAT_142d7fe58;

// A combat path (shared path, StraightPath request, Location destination): the shared-path base part (torn down by FUN_140862e70)
// up to +0x98, then the request's reference-counted pointer.
struct CombatPathStraightPathLocation10850
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<DeletedRefObject> m_request;  // 98

	void FUN_141210850();
	void FUN_1411d9840();
	void FUN_140862e70();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0x98, then the base part's teardown.
void CombatPathStraightPathLocation10850::FUN_141210850()
{
	m_vtable = &DAT_142d7fe58;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_request.Release();
	FUN_140862e70();
}
}   // namespace f4m_141210850

// @f4 0x1412108a0
namespace f4m_1412108a0 {
struct Object;
class Type1_98;

#pragma pack(push, 1)
struct Object
{
	void** pVtable;
	char pad08[0xc];
	unsigned int u14;
	char pad18[0x80];
	Type1_98* p98;
	BSTArrayHeapAllocator ka0;
	unsigned int ub0;
	char padb4[0x4];
	BSTArrayHeapAllocator kb8;
	unsigned int uc8;
};
#pragma pack(pop)

class Type1_98
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern void* DAT_142d7f618[];
void FUN_1411d9840();
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_140862e70(Object*);

void FUN_1412108a0(Object* apThis)
{
	apThis->pVtable = DAT_142d7f618;
	if ((apThis->u14 - 1) <= 3)
	{
	FUN_1411d9840();
	}
	if (apThis->kb8.data)
	{
	apThis->kb8.Deallocate();
	apThis->uc8 = 0;
	}
	FUN_141b10fc0(&apThis->uc8);
	FUN_141b11250(&apThis->kb8);
	if (apThis->ka0.data)
	{
	apThis->ka0.Deallocate();
	apThis->ub0 = 0;
	}
	FUN_141b10fc0(&apThis->ub0);
	FUN_141b11250(&apThis->ka0);
	Type1_98* v0 = apThis->p98;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	FUN_140862e70(apThis);
}
}   // namespace f4m_1412108a0

// @f4 0x141210970
namespace f4m_141210970 {
struct Object;
class Type1_e8;

struct Object
{
	void** pVtable;
	char pad08[0xc];
	unsigned int u14;
	char pad18[0x80];
	void** pVtable98;
	char pada0[0x30];
	BSTArrayHeapAllocator kd0;
	unsigned int ue0;
	char pade4[0x4];
	Type1_e8* pe8;
	BSTArrayHeapAllocator kf0;
	unsigned int u100;
};

class Type1_e8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern void* DAT_142d7fa38[];
extern void* DAT_142d7fb30[];
void FUN_1411d9840();
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_140862e70(Object*);

void FUN_141210970(Object* apThis)
{
	apThis->pVtable = DAT_142d7fa38;
	apThis->pVtable98 = DAT_142d7fb30;
	if ((apThis->u14 - 1) <= 3)
	{
	FUN_1411d9840();
	}
	if (apThis->kd0.data)
	{
	apThis->kd0.Deallocate();
	apThis->ue0 = 0;
	}
	FUN_141b10fc0(&apThis->ue0);
	FUN_141b11250(&apThis->kd0);
	if (apThis->kf0.data)
	{
	apThis->kf0.Deallocate();
	apThis->u100 = 0;
	}
	FUN_141b10fc0(&apThis->u100);
	FUN_141b11250(&apThis->kf0);
	Type1_e8* v0 = apThis->pe8;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	FUN_140862e70(apThis);
}
}   // namespace f4m_141210970

// @f4 0x141210a50
namespace f4m_141210a50 {
// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x40];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6B@
extern const void* const DAT_142d82288[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6BCombatPathDestinationFollowActor@@@ (offset 0x78)
extern const void* const DAT_142d82380[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);
void FUN_141211b30(void* request);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor_Destructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path)
{
    path->vtable = DAT_142d82288;
    path->destinationVtable = DAT_142d82380;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_141211b30(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1408ab4f0(path);
}
}   // namespace f4m_141210a50

// @f4 0x141210ac0
namespace f4m_141210ac0 {
// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_CoveredPath_RequestFlight_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d80da8[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x78)
extern const void* const DAT_142d80ea0[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestFlight_DestinationActor* path);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestFlight_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_CoveredPath_RequestFlight_DestinationActor_Destructor(CombatPathT_CoveredPath_RequestFlight_DestinationActor* path)
{
    path->vtable = DAT_142d80da8;
    path->destinationVtable = DAT_142d80ea0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1408ab4f0(path);
}
}   // namespace f4m_141210ac0

// @f4 0x141210b20
namespace f4m_141210b20 {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
extern const void* const DAT_142d80558[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);  // scalar deleting destructor
    volatile long refCount;  // 08
};

struct CombatPath {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t state;              // 14
    char pad18[0x60];
    RefCountedObject* request;   // 78

    void FUN_141210b20();
};
// Stop the path while it is pending or running.
void FUN_1411d9840(CombatPath* path);
// Base class destructor.
void FUN_1408ab4f0(CombatPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPath::FUN_141210b20()
{
    vftable = DAT_142d80558;
    if (state >= 1 && state <= 4)
    {
        FUN_1411d9840(this);
    }
    RefCountedObject* object = request;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
    {
        object->DeleteThis(1);
    }
    FUN_1408ab4f0(this);
}
}   // namespace f4m_141210b20

// @f4 0x141210b70
namespace f4m_141210b70 {
struct SharedPathData
{
    virtual void Destroy(uint32_t deleteFlags);
    long references;
};

struct CombatPath
{
    const void* vtable;
    uint8_t pathStateData[12];
    uint32_t state;
    uint8_t pathRequestData[0x60];
    const void* destinationVtable;
    uint8_t destinationData[0x30];
    SharedPathData* sharedData;
};

extern const char DAT_142d80968;
extern const char DAT_142d80a60;
void FUN_1411d9840(CombatPath* path);
void FUN_1408ab4f0(CombatPath* path);

void FUN_141210b70(CombatPath* path)
{
    path->vtable = &DAT_142d80968;
    path->destinationVtable = &DAT_142d80a60;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);

    SharedPathData* data = path->sharedData;
    if (data && !_InterlockedDecrement(&data->references))
        data->Destroy(1);

    return FUN_1408ab4f0(path);
}
}   // namespace f4m_141210b70

// @f4 0x141210bd0
namespace f4m_141210bd0 {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
extern const void* const DAT_142d81dd8[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);  // scalar deleting destructor
    volatile long refCount;  // 08
};

struct CombatPath {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t state;              // 14
    char pad18[0x60];
    RefCountedObject* request;   // 78

    void FUN_141210bd0();
};
// Stop the path while it is pending or running.
void FUN_1411d9840(CombatPath* path);
// Base class destructor.
void FUN_1408ab4f0(CombatPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPath::FUN_141210bd0()
{
    vftable = DAT_142d81dd8;
    if (state >= 1 && state <= 4)
    {
        FUN_1411d9840(this);
    }
    RefCountedObject* object = request;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
    {
        object->DeleteThis(1);
    }
    FUN_1408ab4f0(this);
}
}   // namespace f4m_141210bd0

// @f4 0x141210c20
namespace f4m_141210c20 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The base part's class: only its virtual destructor is used here.
class CombatCoveredPath
{
public:
	virtual ~CombatCoveredPath();
};

// The Hover request's array (an array of 0x50-byte elements; the stand-in holds only its data pointer); its teardown is FUN_1407945b0.
struct HoverPointArray
{
	uint64_t unk00;  // 00

	void FUN_1407945b0();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d819d8, the vtable this teardown installs).
extern const void* DAT_142d819d8;

// A combat path (covered path, Hover request, None destination): the CombatCoveredPath base part (destroyed by ~CombatCoveredPath)
// up to +0x78, then the request's reference-counted pointer and the member at +0x80.
struct CombatPathHoverNone10c20
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70;  // 58-77
	NiPointer<DeletedRefObject> m_request;  // 78
	HoverPointArray m_member;  // 80

	void FUN_141210c20();
	void FUN_1411d9840();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the member at +0x80,
// releases the pointer at +0x78, then the base part's teardown.
void CombatPathHoverNone10c20::FUN_141210c20()
{
	m_vtable = &DAT_142d819d8;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_member.FUN_1407945b0();
	m_request.Release();
	reinterpret_cast<CombatCoveredPath*>(this)->CombatCoveredPath::~CombatCoveredPath();
}
}   // namespace f4m_141210c20

// @f4 0x141210c80
namespace f4m_141210c80 {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
extern const void* const DAT_142d815d8[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);  // scalar deleting destructor
    volatile long refCount;  // 08
};

struct CombatPath {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t state;              // 14
    char pad18[0x60];
    RefCountedObject* request;   // 78

    void FUN_141210c80();
};
// Stop the path while it is pending or running.
void FUN_1411d9840(CombatPath* path);
// Base class destructor.
void FUN_1408ab4f0(CombatPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPath::FUN_141210c80()
{
    vftable = DAT_142d815d8;
    if (state >= 1 && state <= 4)
    {
        FUN_1411d9840(this);
    }
    RefCountedObject* object = request;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
    {
        object->DeleteThis(1);
    }
    FUN_1408ab4f0(this);
}
}   // namespace f4m_141210c80

// @f4 0x141210cd0
namespace f4m_141210cd0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xc];
    int m14; // +0x14
    uint8_t pad18[0x60];
    Object2* m78; // +0x78
    void* m80; // +0x80
    uint8_t pad88[0x8];
    int m90; // +0x90
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern unsigned char DAT_142d7ecd8[];
void FUN_1408ab4f0(void*);
void* FUN_1411d9840(Object*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

void FUN_141210cd0(Object* apArg1)
{
    apArg1->m0 = DAT_142d7ecd8;
    if (((unsigned int)(apArg1->m14 - 1)) <= 3)
    {
        FUN_1411d9840(apArg1);
    }
    if (apArg1->m80 != 0)
    {
        FUN_141b111f0(&apArg1->m80);
        apArg1->m90 = 0;
    }
    FUN_141b10fc0(&apArg1->m90);
    FUN_141b11250(&apArg1->m80);
    if (apArg1->m78 != 0)
    {
        Object2* value5 = apArg1->m78;
        if (_InterlockedDecrement((long*)&apArg1->m78->m8) == 0)
        {
            value5->vf0(1);
        }
    }
    FUN_1408ab4f0(apArg1);
}
}   // namespace f4m_141210cd0

// @f4 0x141210d60
namespace f4m_141210d60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xc];
    int m14; // +0x14
    uint8_t pad18[0x60];
    void* m78; // +0x78
    uint8_t pad80[0x30];
    void* mb0; // +0xb0
    uint8_t padb8[0x8];
    int mc0; // +0xc0
    uint8_t padc4[0x4];
    Object2* mc8; // +0xc8
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern unsigned char DAT_142d7f0e8[];
extern unsigned char DAT_142d7f1e0[];
void FUN_1408ab4f0(void*);
void* FUN_1411d9840(Object*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

void FUN_141210d60(Object* apArg1)
{
    apArg1->m0 = DAT_142d7f0e8;
    apArg1->m78 = DAT_142d7f1e0;
    if (((unsigned int)(apArg1->m14 - 1)) <= 3)
    {
        FUN_1411d9840(apArg1);
    }
    if (apArg1->mb0 != 0)
    {
        FUN_141b111f0(&apArg1->mb0);
        apArg1->mc0 = 0;
    }
    FUN_141b10fc0(&apArg1->mc0);
    FUN_141b11250(&apArg1->mb0);
    if (apArg1->mc8 != 0)
    {
        Object2* value5 = apArg1->mc8;
        if (_InterlockedDecrement((long*)&apArg1->mc8->m8) == 0)
        {
            value5->vf0(1);
        }
    }
    FUN_1408ab4f0(apArg1);
}
}   // namespace f4m_141210d60

// @f4 0x141210e00
namespace f4m_141210e00 {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
extern const void* const DAT_142d811d8[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);  // scalar deleting destructor
    volatile long refCount;  // 08
};

struct CombatPath {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t state;              // 14
    char pad18[0x60];
    RefCountedObject* request;   // 78

    void FUN_141210e00();
};
// Stop the path while it is pending or running.
void FUN_1411d9840(CombatPath* path);
// Base class destructor.
void FUN_1408ab4f0(CombatPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPath::FUN_141210e00()
{
    vftable = DAT_142d811d8;
    if (state >= 1 && state <= 4)
    {
        FUN_1411d9840(this);
    }
    RefCountedObject* object = request;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
    {
        object->DeleteThis(1);
    }
    FUN_1408ab4f0(this);
}
}   // namespace f4m_141210e00

// @f4 0x141210e50
namespace f4m_141210e50 {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
extern const void* const DAT_142d80158[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);  // scalar deleting destructor
    volatile long refCount;  // 08
};

struct CombatPath {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t state;              // 14
    char pad18[0x60];
    RefCountedObject* request;   // 78

    void FUN_141210e50();
};
// Stop the path while it is pending or running.
void FUN_1411d9840(CombatPath* path);
// Base class destructor.
void FUN_1408ab4f0(CombatPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPath::FUN_141210e50()
{
    vftable = DAT_142d80158;
    if (state >= 1 && state <= 4)
    {
        FUN_1411d9840(this);
    }
    RefCountedObject* object = request;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
    {
        object->DeleteThis(1);
    }
    FUN_1408ab4f0(this);
}
}   // namespace f4m_141210e50

// @f4 0x141210ea0
namespace f4m_141210ea0 {
// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_CoveredPath_RequestStandard_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d7e8a8[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x78)
extern const void* const DAT_142d7e9a0[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestStandard_DestinationActor* path);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestStandard_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_CoveredPath_RequestStandard_DestinationActor_Destructor(CombatPathT_CoveredPath_RequestStandard_DestinationActor* path)
{
    path->vtable = DAT_142d7e8a8;
    path->destinationVtable = DAT_142d7e9a0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1408ab4f0(path);
}
}   // namespace f4m_141210ea0

// @f4 0x141210f00
namespace f4m_141210f00 {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
extern const void* const DAT_142d7e058[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);  // scalar deleting destructor
    volatile long refCount;  // 08
};

struct CombatPath {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t state;              // 14
    char pad18[0x60];
    RefCountedObject* request;   // 78

    void FUN_141210f00();
};
// Stop the path while it is pending or running.
void FUN_1411d9840(CombatPath* path);
// Base class destructor.
void FUN_1408ab4f0(CombatPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPath::FUN_141210f00()
{
    vftable = DAT_142d7e058;
    if (state >= 1 && state <= 4)
    {
        FUN_1411d9840(this);
    }
    RefCountedObject* object = request;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
    {
        object->DeleteThis(1);
    }
    FUN_1408ab4f0(this);
}
}   // namespace f4m_141210f00

// @f4 0x141210f50
namespace f4m_141210f50 {
extern const void* const DAT_142d7e468[];
extern const void* const DAT_142d7e560[];

struct PathReference
{
    virtual void Destroy(uint32_t flags);
    volatile long references;
};

struct CombatCoveredPath
{
    const void* const* dispatch;
    uint64_t field08;
    uint32_t field10;
    uint32_t state;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    const void* const* requestDispatch;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint64_t fielda0;
    uint64_t fielda8;
    PathReference* destination;
};

void FUN_1411d9840(CombatCoveredPath* path);
void FUN_1408ab4f0(CombatCoveredPath* path);

void FUN_141210f50(CombatCoveredPath* path)
{
    path->dispatch = DAT_142d7e468;
    path->requestDispatch = DAT_142d7e560;
    if (path->state - 1u <= 3u)
        FUN_1411d9840(path);

    PathReference* destination = path->destination;
    if (destination && !_InterlockedDecrement(&destination->references))
        destination->Destroy(1);

    FUN_1408ab4f0(path);
}
}   // namespace f4m_141210f50

// @f4 0x141210fb0
namespace f4m_141210fb0 {
class CountedObject
{
public:
    virtual ~CountedObject();

    long refCount;  // 08
};

struct CombatCoveredPathStraight
{
    const void* const* vtable;   // 00
    uint32_t refCount;           // 08
    uint32_t unk0C;              // 0C
    uint32_t unk10;              // 10
    int32_t state;               // 14
    uint8_t unk18[0x60];         // 18
    CountedObject* request;      // 78

    bool IsInProgress() const { return state >= 1 && state <= 4; }
    void FUN_141210fb0();
};

extern const void* DAT_142d7fd58[];

void FUN_1411d9840(CombatCoveredPathStraight* path);
void FUN_1408ab4f0(CombatCoveredPathStraight* path);

// Destroys the path: stops it while it is still in progress, releases the request, then runs the base teardown.
void CombatCoveredPathStraight::FUN_141210fb0()
{
    vtable = DAT_142d7fd58;
    if (IsInProgress())
        FUN_1411d9840(this);
    CountedObject* current = request;
    if (current && _InterlockedDecrement(&current->refCount) == 0)
        delete current;
    FUN_1408ab4f0(this);
}
}   // namespace f4m_141210fb0
