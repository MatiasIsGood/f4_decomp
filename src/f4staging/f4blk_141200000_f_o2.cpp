// src/f4staging/f4blk_141200000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14120f490
namespace f4m_14120f490 {
struct BSTTuple3UintFloatNiPoint3;  // BSTTuple3<uint,float,NiPoint3>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple3<uint,float,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTuple3UintFloatNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14120f490();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTuple3UintFloatNiPoint3Array::FUN_14120f490()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14120f490

// @f4 0x14120f4d0
namespace f4m_14120f4d0 {
struct BSTTupleBGSWorldLocationFloat;  // BSTTuple<BGSWorldLocation,float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSTArrayHeapAllocator>
struct BSTTupleBGSWorldLocationFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14120f4d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSWorldLocationFloatArray::FUN_14120f4d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14120f4d0

// @f4 0x14120fa20
namespace f4m_14120fa20 {
extern uint64_t DAT_145ac6198;

void FUN_141211b30(void*);
void FUN_1408638f0(void*);

void FUN_14120fa20(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    FUN_141211b30(adjustedPtr);
    FUN_1408638f0(apArg1);
}
}   // namespace f4m_14120fa20

// @f4 0x14120fa50
namespace f4m_14120fa50 {
extern uint64_t DAT_145ac6198;

void FUN_141211b30(void*);
void FUN_1408638f0(void*);

void FUN_14120fa50(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    FUN_141211b30(adjustedPtr);
    FUN_1408638f0(apArg1);
}
}   // namespace f4m_14120fa50

// @f4 0x14120fa80
namespace f4m_14120fa80 {
extern uint64_t DAT_145ac6198;

void FUN_141211b30(void*);
void FUN_1408638f0(void*);

void FUN_14120fa80(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    FUN_141211b30(adjustedPtr);
    FUN_1408638f0(apArg1);
}
}   // namespace f4m_14120fa80

// @f4 0x14120fab0
namespace f4m_14120fab0 {
struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
    uint8_t unknown081[0x3f];
    uint8_t unknown0c0[0x110];
};

void FUN_140863bd0(uint8_t* element);
void FUN_1424891c0(uint8_t* field);
void FUN_1411e36f0(Object* object);

void FUN_14120fab0(Object* object)
{
    uint8_t* element = &object->unknown0c0[0x110];
    for (int i = 1; i >= 0; --i)
    {
        element -= 0x88;
        FUN_140863bd0(element);
    }
    FUN_1424891c0(&object->unknown080);
    FUN_1411e36f0(object);
}
}   // namespace f4m_14120fab0

// @f4 0x14120fb50
namespace f4m_14120fb50 {
extern "C" void FUN_141211b30(void* self);

struct RefCounted_14110e600 {
    void** vtable;
    volatile long refCount;
};

extern "C" void FUN_14120fb50(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_141211b30(p + 8);
    RefCounted_14110e600* obj = *reinterpret_cast<RefCounted_14110e600**>(p);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtable = obj->vtable;
            typedef void (*DeletingDtor)(RefCounted_14110e600*, int);
            DeletingDtor fn = reinterpret_cast<DeletingDtor>(vtable[0]);
            fn(obj, 1);
        }
    }
}
}   // namespace f4m_14120fb50

// @f4 0x14120fb90
namespace f4m_14120fb90 {
// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x40];
    CombatPathRefObject* shared118;
    char request120[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6B@
extern const void* const DAT_142d824a8[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6BCombatPathDestinationFollowActor@@@ (offset 0xd0)
extern const void* const DAT_142d825a0[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);
void FUN_141211b30(void* request);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);

// src: RTTI (destructor of the CombatPathT above; its scalar deleting destructor is slot 0)
void CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor_Destructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path)
{
    path->vtable = DAT_142d824a8;
    path->destinationVtable = DAT_142d825a0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_141211b30(path->request120);
    if (CombatPathRefObject* shared = path->shared118) {
        if (_InterlockedDecrement(&shared->refCount) == 0)
            delete shared;
    }
    FUN_140862cd0(path);
}
}   // namespace f4m_14120fb90

// @f4 0x14120fc00
namespace f4m_14120fc00 {
class CombatCoveredPath;
class CombatPathRequestFlight;
class CombatPathDestinationActor;
template <class T> class CombatSharedPathT;
template <class Path, class Request, class Destination> class CombatPathT;

// Intrusively refcounted object held by the path (count at +8, deleted through its virtual destructor).
struct RefCounted14120fc00
{
    virtual ~RefCounted14120fc00();
    volatile long refCount;   // 08
};

extern void FUN_1411d9840(void* path);   // cancels the pending path request
extern void FUN_140862cd0(void* path);   // base path destructor
extern void* DAT_142d810c0;              // vtable of the secondary interface at +0xd0

template <>
class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>
{
public:
    virtual ~CombatPathT();

    uint32_t unk08;                     // 08
    uint32_t unk0c;                     // 0c
    uint32_t unk10;                     // 10
    uint32_t requestState;              // 14
    uint8_t unk18[0xd0 - 0x18];         // 18
    void* secondaryVtbl;                // d0
    uint8_t unkd8[0x110 - 0xd8];        // d8
    RefCounted14120fc00* sharedData;    // 110
};

// src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6B@ is the vtable it stores)
CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::~CombatPathT()
{
    secondaryVtbl = &DAT_142d810c0;
    if (requestState - 1 <= 3u) {
        FUN_1411d9840(this);
    }
    RefCounted14120fc00* data = sharedData;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        delete data;
    }
    FUN_140862cd0(this);
}
}   // namespace f4m_14120fc00

// @f4 0x14120fc60
namespace f4m_14120fc60 {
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

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d80758, the vtable this teardown installs).
extern const void* DAT_142d80758;

// A combat path (shared covered path, Flight request, Location destination): the shared-path base part (torn down by FUN_140862cd0)
// up to +0xd0, then the request's reference-counted pointer.
struct CombatPathFlightLocation0fc60
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;  // 98-CF
	NiPointer<DeletedRefObject> m_request;  // D0

	void FUN_14120fc60();
	void FUN_1411d9840();
	void FUN_140862cd0();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0xd0, then the base part's teardown.
void CombatPathFlightLocation0fc60::FUN_14120fc60()
{
	m_vtable = &DAT_142d80758;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_request.Release();
	FUN_140862cd0();
}
}   // namespace f4m_14120fc60

// @f4 0x14120fcb0
namespace f4m_14120fcb0 {
// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const DAT_142d80b88[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0xd0)
extern const void* const DAT_142d80c80[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef* path);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef_Destructor(CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef* path)
{
    path->vtable = DAT_142d80b88;
    path->destinationVtable = DAT_142d80c80;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862cd0(path);
}
}   // namespace f4m_14120fcb0

// @f4 0x14120fd10
namespace f4m_14120fd10 {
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

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d81fd8, the vtable this teardown installs).
extern const void* DAT_142d81fd8;

// A combat path (shared covered path, FlyingAttack request, None destination): the shared-path base part (torn down by FUN_140862cd0)
// up to +0xd0, then the request's reference-counted pointer.
struct CombatPathFlyingAttackNone0fd10
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;  // 98-CF
	NiPointer<DeletedRefObject> m_request;  // D0

	void FUN_14120fd10();
	void FUN_1411d9840();
	void FUN_140862cd0();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0xd0, then the base part's teardown.
void CombatPathFlyingAttackNone0fd10::FUN_14120fd10()
{
	m_vtable = &DAT_142d81fd8;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_request.Release();
	FUN_140862cd0();
}
}   // namespace f4m_14120fd10

// @f4 0x14120fd60
namespace f4m_14120fd60 {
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

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d81bd8, the vtable this teardown installs).
extern const void* DAT_142d81bd8;

// A combat path (shared covered path, Hover request, None destination): the shared-path base part (torn down by FUN_140862cd0)
// up to +0xd0, then the request's reference-counted pointer and the member at +0xd8.
struct CombatPathHoverNone0fd60
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;  // 98-CF
	NiPointer<DeletedRefObject> m_request;  // D0
	HoverPointArray m_member;  // D8

	void FUN_14120fd60();
	void FUN_1411d9840();
	void FUN_140862cd0();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the member at +0xd8,
// releases the pointer at +0xd0, then the base part's teardown.
void CombatPathHoverNone0fd60::FUN_14120fd60()
{
	m_vtable = &DAT_142d81bd8;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_member.FUN_1407945b0();
	m_request.Release();
	FUN_140862cd0();
}
}   // namespace f4m_14120fd60

// @f4 0x14120fdc0
namespace f4m_14120fdc0 {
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

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d817d8, the vtable this teardown installs).
extern const void* DAT_142d817d8;

// A combat path (shared covered path, Landing request, Location destination): the shared-path base part (torn down by FUN_140862cd0)
// up to +0xd0, then the request's reference-counted pointer.
struct CombatPathLandingLocation0fdc0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;  // 98-CF
	NiPointer<DeletedRefObject> m_request;  // D0

	void FUN_14120fdc0();
	void FUN_1411d9840();
	void FUN_140862cd0();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0xd0, then the base part's teardown.
void CombatPathLandingLocation0fdc0::FUN_14120fdc0()
{
	m_vtable = &DAT_142d817d8;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_request.Release();
	FUN_140862cd0();
}
}   // namespace f4m_14120fdc0

// @f4 0x14120fe10
namespace f4m_14120fe10 {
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
};
#pragma pack(pop)

class Type1_d0
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern void* DAT_142d7eed8[];
void FUN_1411d9840();
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_140862cd0(Object*);

void FUN_14120fe10(Object* apThis)
{
	apThis->pVtable = DAT_142d7eed8;
	if ((apThis->u14 - 1) <= 3)
	{
	FUN_1411d9840();
	}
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
}   // namespace f4m_14120fe10

// @f4 0x14120fea0
namespace f4m_14120fea0 {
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
};
#pragma pack(pop)

class Type1_120
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern void* DAT_142d7f308[];
extern void* DAT_142d7f400[];
void FUN_1411d9840();
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_140862cd0(Object*);

void FUN_14120fea0(Object* apThis)
{
	apThis->pVtable = DAT_142d7f308;
	apThis->pVtabled0 = DAT_142d7f400;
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
}   // namespace f4m_14120fea0

// @f4 0x14120ff40
namespace f4m_14120ff40 {
// Intrusively counted object deleted through its first virtual (the deleting destructor).
class RefObject
{
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;  // 0x08
};

// Counted pointer released on destruction.
struct RefPointer
{
    ~RefPointer()
    {
        RefObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            current->DeleteThis(1);
    }

    RefObject* object;
};

class CombatCoveredPath;

// Shared combat path over path type T; its teardown runs out of line.  src: RTTI
template <class T>
class CombatSharedPathT
{
public:
    virtual void Update();

    uint8_t pad08[0xc];
    uint32_t state;  // 0x14
    uint8_t pad18[0xb8];
};

typedef CombatSharedPathT<CombatCoveredPath> SharedCoveredPath;

void FUN_1411d9840(SharedCoveredPath* path) throw();
void FUN_140862cd0(SharedCoveredPath* path) throw();

class CombatPathRequestOrbit;
class CombatPathDestinationLocation;

// Combat path specialised by request and destination type; cancels a running request on destruction.  src: RTTI
template <class Base, class Request, class Destination>
class CombatPathT : public Base
{
public:
    virtual ~CombatPathT()
    {
        if (this->state >= 1 && this->state <= 4)
            FUN_1411d9840(this);
    }

    RefPointer target;  // 0xd0
};

// Orbit path around a location.
class OrbitPath : public CombatPathT<SharedCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>
{
public:
    void FUN_14120ff40();
};

// Destructor: cancels the request, drops the target and tears down the shared path.
void OrbitPath::FUN_14120ff40()
{
    this->CombatPathT<SharedCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::~CombatPathT();
    FUN_140862cd0(this);
}
}   // namespace f4m_14120ff40

// @f4 0x14120ff90
namespace f4m_14120ff90 {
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

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d80358, the vtable this teardown installs).
extern const void* DAT_142d80358;

// A combat path (shared covered path, RotatePath request, Location destination): the shared-path base part (torn down by FUN_140862cd0)
// up to +0xd0, then the request's reference-counted pointer.
struct CombatPathRotatePathLocation0ff90
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;  // 98-CF
	NiPointer<DeletedRefObject> m_request;  // D0

	void FUN_14120ff90();
	void FUN_1411d9840();
	void FUN_140862cd0();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4,
// releases the pointer at +0xd0, then the base part's teardown.
void CombatPathRotatePathLocation0ff90::FUN_14120ff90()
{
	m_vtable = &DAT_142d80358;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_request.Release();
	FUN_140862cd0();
}
}   // namespace f4m_14120ff90

// @f4 0x14120ffe0
namespace f4m_14120ffe0 {
// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d7eac8[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0xd0)
extern const void* const DAT_142d7ebc0[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor* path);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor_Destructor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor* path)
{
    path->vtable = DAT_142d7eac8;
    path->destinationVtable = DAT_142d7ebc0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862cd0(path);
}
}   // namespace f4m_14120ffe0
