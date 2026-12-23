// src/f4staging/f4blk_141120000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x141125000
namespace f4m_141125000 {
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

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// The base part, torn down by FUN_1408638f0, which hands back a pointer.
struct CountedOwnerBase
{
	void* m_unk000;  // 000
	void* m_unk008;  // 008
	void* m_unk010;  // 010
	void* m_unk018;  // 018
	void* m_unk020;  // 020
	void* m_unk028;  // 028
	void* m_unk030;  // 030
	void* m_unk038;  // 038
	void* m_unk040;  // 040
	void* m_unk048;  // 048
	void* m_unk050;  // 050
	void* m_unk058;  // 058
	void* m_unk060;  // 060
	void* m_unk068;  // 068
	void* m_unk070;  // 070
	void* m_unk078;  // 078
	void* m_unk080;  // 080
	void* m_unk088;  // 088
	void* m_unk090;  // 090
	void* m_unk098;  // 098
	void* m_unk0A0;  // 0A0
	void* m_unk0A8;  // 0A8
	void* m_unk0B0;  // 0B0
	void* m_unk0B8;  // 0B8
	void* m_unk0C0;  // 0C0
	void* m_unk0C8;  // 0C8
	void* m_unk0D0;  // 0D0
	void* m_unk0D8;  // 0D8
	void* m_unk0E0;  // 0E0
	void* m_unk0E8;  // 0E8
	void* m_unk0F0;  // 0F0
	void* m_unk0F8;  // 0F8
	void* m_unk100;  // 100
	void* m_unk108;  // 108
	void* m_unk110;  // 110
	void* m_unk118;  // 118
	void* m_unk120;  // 120
	void* m_unk128;  // 128
	void* m_unk130;  // 130
	void* m_unk138;  // 138
	void* m_unk140;  // 140
	void* m_unk148;  // 148
	void* m_unk150;  // 150
	void* m_unk158;  // 158
	void* m_unk160;  // 160
	void* m_unk168;  // 168
	void* m_unk170;  // 170
	void* m_unk178;  // 178
	void* m_unk180;  // 180
	void* m_unk188;  // 188
	void* m_unk190;  // 190
	void* m_unk198;  // 198
	void* m_unk1A0;  // 1A0
	void* m_unk1A8;  // 1A8
	void* m_unk1B0;  // 1B0
	void* m_unk1B8;  // 1B8
	void* m_unk1C0;  // 1C0
	void* m_unk1C8;  // 1C8
	void* m_unk1D0;  // 1D0
	void* m_unk1D8;  // 1D8
	void* m_unk1E0;  // 1E0
	void* m_unk1E8;  // 1E8
	void* m_unk1F0;  // 1F0

	void* FUN_1408638f0();
};

// Tears down the member at +0x238 through FUN_140861d80, releases the pointers at +0x228, +0x220, +0x200, +0x1f8, then tears the base part down and returns what that teardown returns.
struct QuadReleaseOwnerB : CountedOwnerBase
{
	NiPointer<NiRefObject> m_object1F8;  // 1F8
	NiPointer<NiRefObject> m_object200;  // 200
	void*                  m_unk208;     // 208
	void*                  m_unk210;     // 210
	void*                  m_unk218;     // 218
	NiPointer<NiRefObject> m_object220;  // 220
	NiPointer<NiRefObject> m_object228;  // 228
	void*                  m_unk230;     // 230
	MemberAt30             m_member;       // 238

	void* FUN_141125000();
};

void* QuadReleaseOwnerB::FUN_141125000()
{
	FUN_140861d80(&m_member);
	m_object228.Release();
	m_object220.Release();
	m_object200.Release();
	m_object1F8.Release();
	return CountedOwnerBase::FUN_1408638f0();
}
}   // namespace f4m_141125000

// @f4 0x1411250e0
namespace f4m_1411250e0 {
void FUN_140863bd0(void*);
void FUN_1411e36f0(void*);

void FUN_1411250e0(void* apArg1)
{
    FUN_140863bd0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    FUN_1411e36f0(apArg1);
}
}   // namespace f4m_1411250e0

// @f4 0x141125100
namespace f4m_141125100 {
void FUN_140863bd0(void*);
void FUN_1411e36f0(void*);

void FUN_141125100(void* apArg1)
{
    FUN_140863bd0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    FUN_1411e36f0(apArg1);
}
}   // namespace f4m_141125100

// @f4 0x141125120
namespace f4m_141125120 {
struct Elem_141125120 { char data[0x88]; };

struct Owner_141125120
{
    char base[0x80];
    char part[0x40];                // 0x80
    Elem_141125120 elems[2];        // 0xc0

    void FUN_141125120();
};

void FUN_140863bd0(Elem_141125120* e) throw();
void FUN_1424891c0(void* p) throw();
void FUN_1411e36f0(void* p) throw();

void Owner_141125120::FUN_141125120()
{
    Elem_141125120* p = elems + 2;
    for (int i = 1; i >= 0; --i)
    {
        --p;
        FUN_140863bd0(p);
    }
    FUN_1424891c0(part);
    FUN_1411e36f0(this);
}
}   // namespace f4m_141125120

// @f4 0x1411251e0
namespace f4m_1411251e0 {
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

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// Tears down the member at +0x68 through FUN_140861d80, then releases the pointers at +0x58, +0x50, +0x30
// and +0 (the last one to an object deleted through its virtual destructor).
struct FourPointersWithMember
{
	NiPointer<DeletedRefObject> m_first;   // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_second;  // 30
	void*                  unk38;     // 38
	void*                  unk40;     // 40
	void*                  unk48;     // 48
	NiPointer<NiRefObject> m_third;   // 50
	NiPointer<NiRefObject> m_fourth;  // 58
	void*                  unk60;     // 60
	MemberAt30             m_member;  // 68

	void FUN_1411251e0();
};

void FourPointersWithMember::FUN_1411251e0()
{
	FUN_140861d80(&m_member);
	m_fourth.Release();
	m_third.Release();
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1411251e0

// @f4 0x141125260
namespace f4m_141125260 {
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

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// Tears down the member at +0x70 through FUN_140861d80, then releases the pointers at +0x60, +0x58, +0x38, +0x30
// and +0 (the last one to an object deleted through its virtual destructor).
struct FivePointersWithMember_141125260
{
	NiPointer<DeletedRefObject> m_first;   // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_second;  // 30
	NiPointer<NiRefObject> m_third;   // 38
	void*                  unk40;     // 40
	void*                  unk48;     // 48
	void*                  unk50;     // 50
	NiPointer<NiRefObject> m_fourth;  // 58
	NiPointer<NiRefObject> m_fifth;   // 60
	void*                  unk68;     // 68
	MemberAt30             m_member;  // 70

	void FUN_141125260();
};

void FivePointersWithMember_141125260::FUN_141125260()
{
	FUN_140861d80(&m_member);
	m_fifth.Release();
	m_fourth.Release();
	m_third.Release();
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141125260

// @f4 0x141125310
namespace f4m_141125310 {
// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d6d3f8[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0xd0)
extern const void* const DAT_142d6d4f0[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path);
void FUN_1411251e0(void* request);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor_Destructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path)
{
    path->vtable = DAT_142d6d3f8;
    path->destinationVtable = DAT_142d6d4f0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1411251e0(path->request);
    FUN_140862cd0(path);
}
}   // namespace f4m_141125310

// @f4 0x141125360
namespace f4m_141125360 {
// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d6ca78[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0xd0)
extern const void* const DAT_142d6cb70[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path);
void FUN_141125260(void* request);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor_Destructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path)
{
    path->vtable = DAT_142d6ca78;
    path->destinationVtable = DAT_142d6cb70;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_141125260(path->request);
    FUN_140862cd0(path);
}
}   // namespace f4m_141125360

// @f4 0x1411253b0
namespace f4m_1411253b0 {
uint64_t FUN_140862cd0(uint64_t);
class DispatchInterface1411253b0_3c {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_1411d9840();

extern unsigned char DAT_142d6cf28[];

uint64_t FUN_1411253b0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d6cf28);
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    if (!((value191 - 1) > 3)) {
        FUN_1411d9840();
    }
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0xd0);
    if (!(value341 == 0)) {
        const uint32_t atomicValue461 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value341 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue461 != 0)) {
            const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<DispatchInterface1411253b0_3c*>(value341)->Invoke(1);
        }
    }
    return FUN_140862cd0(arg1);
}
}   // namespace f4m_1411253b0

// @f4 0x141125400
namespace f4m_141125400 {
// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d6d2e8[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const DAT_142d6d3e0[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path);
void FUN_1411251e0(void* request);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor_Destructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path)
{
    path->vtable = DAT_142d6d2e8;
    path->destinationVtable = DAT_142d6d3e0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1411251e0(path->request);
    FUN_140862e70(path);
}
}   // namespace f4m_141125400

// @f4 0x141125450
namespace f4m_141125450 {
// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d6c968[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const DAT_142d6ca60[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path);
void FUN_141125260(void* request);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor_Destructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path)
{
    path->vtable = DAT_142d6c968;
    path->destinationVtable = DAT_142d6ca60;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_141125260(path->request);
    FUN_140862e70(path);
}
}   // namespace f4m_141125450

// @f4 0x1411254a0
namespace f4m_1411254a0 {
uint64_t FUN_140862e70(uint64_t);
class DispatchInterface1411254a0_3c {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_1411d9840();

extern unsigned char DAT_142d6ce28[];

uint64_t FUN_1411254a0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d6ce28);
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    if (!((value191 - 1) > 3)) {
        FUN_1411d9840();
    }
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    if (!(value341 == 0)) {
        const uint32_t atomicValue461 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value341 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue461 != 0)) {
            const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<DispatchInterface1411254a0_3c*>(value341)->Invoke(1);
        }
    }
    return FUN_140862e70(arg1);
}
}   // namespace f4m_1411254a0

// @f4 0x1411254f0
namespace f4m_1411254f0 {
// vftables (src: RTTI): CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank,
// CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, and its second vftable at +0x78.
extern const void* const DAT_142d6d1d8[];
extern const void* const DAT_142d6d2d0[];

struct CombatPath1411254f0 {
    const void* const* vftable;        // 00
    char pad08[0xc];
    uint32_t state;                    // 14
    char pad18[0x60];
    const void* const* secondVftable;  // 78
    char pad80[0x38];
    char request[8];                   // B8

    void FUN_1411254f0();
};
// Stop the path while it is pending or running.
void FUN_1411d9840(CombatPath1411254f0* path);
// Destructor of the request at +0xb8.
void FUN_1411251e0(void* request);
// Base class destructor.
void FUN_1408ab4f0(CombatPath1411254f0* path);

// src: RTTI - CombatPathT<...Flank..., CombatPathDestinationActor> destructor.
void CombatPath1411254f0::FUN_1411254f0()
{
    vftable = DAT_142d6d1d8;
    secondVftable = DAT_142d6d2d0;
    if (state >= 1 && state <= 4)
    {
        FUN_1411d9840(this);
    }
    FUN_1411251e0(request);
    FUN_1408ab4f0(this);
}
}   // namespace f4m_1411254f0

// @f4 0x141125540
namespace f4m_141125540 {
// vftables (src: RTTI): CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank,
// CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, and its second vftable at +0x78.
extern const void* const DAT_142d6c858[];
extern const void* const DAT_142d6c950[];

struct CombatPath141125540 {
    const void* const* vftable;        // 00
    char pad08[0xc];
    uint32_t state;                    // 14
    char pad18[0x60];
    const void* const* secondVftable;  // 78
    char pad80[0x38];
    char request[8];                   // B8

    void FUN_141125540();
};
// Stop the path while it is pending or running.
void FUN_1411d9840(CombatPath141125540* path);
// Destructor of the request at +0xb8.
void FUN_141125260(void* request);
// Base class destructor.
void FUN_1408ab4f0(CombatPath141125540* path);

// src: RTTI - CombatPathT<...Flank..., CombatPathDestinationActor> destructor.
void CombatPath141125540::FUN_141125540()
{
    vftable = DAT_142d6c858;
    secondVftable = DAT_142d6c950;
    if (state >= 1 && state <= 4)
    {
        FUN_1411d9840(this);
    }
    FUN_141125260(request);
    FUN_1408ab4f0(this);
}
}   // namespace f4m_141125540

// @f4 0x141125590
namespace f4m_141125590 {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
extern const void* const DAT_142d6cd28[];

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

    void FUN_141125590();
};
// Stop the path while it is pending or running.
void FUN_1411d9840(CombatPath* path);
// Base class destructor.
void FUN_1408ab4f0(CombatPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPath::FUN_141125590()
{
    vftable = DAT_142d6cd28;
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
}   // namespace f4m_141125590

// @f4 0x1411255e0
namespace f4m_1411255e0 {
// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d6d0c8[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x40)
extern const void* const DAT_142d6d1c0[];
void FUN_1411d9840(CombatPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path);
void FUN_1411251e0(void* request);
void FUN_1411d8ee0(CombatPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor_Destructor(CombatPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path)
{
    path->vtable = DAT_142d6d0c8;
    path->destinationVtable = DAT_142d6d1c0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1411251e0(path->request);
    FUN_1411d8ee0(path);
}
}   // namespace f4m_1411255e0

// @f4 0x141125630
namespace f4m_141125630 {
// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d6c748[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x40)
extern const void* const DAT_142d6c840[];
void FUN_1411d9840(CombatPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path);
void FUN_141125260(void* request);
void FUN_1411d8ee0(CombatPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor_Destructor(CombatPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path)
{
    path->vtable = DAT_142d6c748;
    path->destinationVtable = DAT_142d6c840;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_141125260(path->request);
    FUN_1411d8ee0(path);
}
}   // namespace f4m_141125630

// @f4 0x141125680
namespace f4m_141125680 {
struct PathDestination
{
    virtual void Delete(uint32_t flags);
    long references;
};

struct CombatPath
{
    const void* vtable;
    uint64_t pathId;
    uint32_t pathFlags;
    uint32_t state;
    uint64_t requestId;
    void* search;
    void* owner;
    void* nodes;
    void* goal;
    PathDestination* destination;
};

extern const void* DAT_142d6cc28;
void FUN_1411d9840(CombatPath* path);
void FUN_1411d8ee0(CombatPath* path);

void FUN_141125680(CombatPath* path)
{
    path->vtable = &DAT_142d6cc28;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);

    PathDestination* destination = path->destination;
    if (destination && !_InterlockedDecrement(&destination->references))
        destination->Delete(1);

    return FUN_1411d8ee0(path);
}
}   // namespace f4m_141125680

// @f4 0x1411256d0
namespace f4m_1411256d0 {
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

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// The base part, torn down by FUN_1411ed740, which hands back a pointer.
struct HolderBase
{
	void* m_unk000;  // 000
	void* m_unk008;  // 008
	void* m_unk010;  // 010
	void* m_unk018;  // 018
	void* m_unk020;  // 020
	void* m_unk028;  // 028
	void* m_unk030;  // 030
	void* m_unk038;  // 038
	void* m_unk040;  // 040
	void* m_unk048;  // 048
	void* m_unk050;  // 050
	void* m_unk058;  // 058
	void* m_unk060;  // 060
	void* m_unk068;  // 068
	void* m_unk070;  // 070
	void* m_unk078;  // 078
	void* m_unk080;  // 080
	void* m_unk088;  // 088
	void* m_unk090;  // 090
	void* m_unk098;  // 098
	void* m_unk0A0;  // 0A0
	void* m_unk0A8;  // 0A8
	void* m_unk0B0;  // 0B0
	void* m_unk0B8;  // 0B8
	void* m_unk0C0;  // 0C0
	void* m_unk0C8;  // 0C8
	void* m_unk0D0;  // 0D0
	void* m_unk0D8;  // 0D8
	void* m_unk0E0;  // 0E0
	void* m_unk0E8;  // 0E8
	void* m_unk0F0;  // 0F0
	void* m_unk0F8;  // 0F8
	void* m_unk100;  // 100
	void* m_unk108;  // 108
	void* m_unk110;  // 110
	void* m_unk118;  // 118
	void* m_unk120;  // 120
	void* m_unk128;  // 128
	void* m_unk130;  // 130
	void* m_unk138;  // 138
	void* m_unk140;  // 140
	void* m_unk148;  // 148
	void* m_unk150;  // 150
	void* m_unk158;  // 158
	void* m_unk160;  // 160
	void* m_unk168;  // 168
	void* m_unk170;  // 170
	void* m_unk178;  // 178
	void* m_unk180;  // 180
	void* m_unk188;  // 188

	void* FUN_1411ed740();
};

// Tears down the member at +0x1c8 through FUN_140861d80, releases the pointers at +0x1b8, +0x1b0, +0x190, then tears the base part down and returns what that teardown returns.
struct TripleReleaseHolder : HolderBase
{
	NiPointer<NiRefObject> m_object190;  // 190
	void*                  m_unk198;     // 198
	void*                  m_unk1A0;     // 1A0
	void*                  m_unk1A8;     // 1A8
	NiPointer<NiRefObject> m_object1B0;  // 1B0
	NiPointer<NiRefObject> m_object1B8;  // 1B8
	void*                  m_unk1C0;     // 1C0
	MemberAt30             m_member;       // 1C8

	void* FUN_1411256d0();
};

void* TripleReleaseHolder::FUN_1411256d0()
{
	FUN_140861d80(&m_member);
	m_object1B8.Release();
	m_object1B0.Release();
	m_object190.Release();
	return HolderBase::FUN_1411ed740();
}
}   // namespace f4m_1411256d0

// @f4 0x141125750
namespace f4m_141125750 {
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

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// The base part, torn down by FUN_1411ed740, which hands back a pointer.
struct HolderBase
{
	void* m_unk000;  // 000
	void* m_unk008;  // 008
	void* m_unk010;  // 010
	void* m_unk018;  // 018
	void* m_unk020;  // 020
	void* m_unk028;  // 028
	void* m_unk030;  // 030
	void* m_unk038;  // 038
	void* m_unk040;  // 040
	void* m_unk048;  // 048
	void* m_unk050;  // 050
	void* m_unk058;  // 058
	void* m_unk060;  // 060
	void* m_unk068;  // 068
	void* m_unk070;  // 070
	void* m_unk078;  // 078
	void* m_unk080;  // 080
	void* m_unk088;  // 088
	void* m_unk090;  // 090
	void* m_unk098;  // 098
	void* m_unk0A0;  // 0A0
	void* m_unk0A8;  // 0A8
	void* m_unk0B0;  // 0B0
	void* m_unk0B8;  // 0B8
	void* m_unk0C0;  // 0C0
	void* m_unk0C8;  // 0C8
	void* m_unk0D0;  // 0D0
	void* m_unk0D8;  // 0D8
	void* m_unk0E0;  // 0E0
	void* m_unk0E8;  // 0E8
	void* m_unk0F0;  // 0F0
	void* m_unk0F8;  // 0F8
	void* m_unk100;  // 100
	void* m_unk108;  // 108
	void* m_unk110;  // 110
	void* m_unk118;  // 118
	void* m_unk120;  // 120
	void* m_unk128;  // 128
	void* m_unk130;  // 130
	void* m_unk138;  // 138
	void* m_unk140;  // 140
	void* m_unk148;  // 148
	void* m_unk150;  // 150
	void* m_unk158;  // 158
	void* m_unk160;  // 160
	void* m_unk168;  // 168
	void* m_unk170;  // 170
	void* m_unk178;  // 178
	void* m_unk180;  // 180
	void* m_unk188;  // 188

	void* FUN_1411ed740();
};

// Tears down the member at +0x1d0 through FUN_140861d80, releases the pointers at +0x1c0, +0x1b8, +0x198, +0x190, then tears the base part down and returns what that teardown returns.
struct QuadReleaseHolder : HolderBase
{
	NiPointer<NiRefObject> m_object190;  // 190
	NiPointer<NiRefObject> m_object198;  // 198
	void*                  m_unk1A0;     // 1A0
	void*                  m_unk1A8;     // 1A8
	void*                  m_unk1B0;     // 1B0
	NiPointer<NiRefObject> m_object1B8;  // 1B8
	NiPointer<NiRefObject> m_object1C0;  // 1C0
	void*                  m_unk1C8;     // 1C8
	MemberAt30             m_member;       // 1D0

	void* FUN_141125750();
};

void* QuadReleaseHolder::FUN_141125750()
{
	FUN_140861d80(&m_member);
	m_object1C0.Release();
	m_object1B8.Release();
	m_object198.Release();
	m_object190.Release();
	return HolderBase::FUN_1411ed740();
}
}   // namespace f4m_141125750

// @f4 0x1411257f0
namespace f4m_1411257f0 {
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

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// Tears down the member at +0x30 through FUN_140861d80, then releases the pointers at +0x20 and +0x18.
struct MemberAndPointersD
{
	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	NiPointer<NiRefObject> m_first;   // 18
	NiPointer<NiRefObject> m_second;  // 20
	void*                  unk28;     // 28
	MemberAt30             m_member;  // 30

	void FUN_1411257f0();
};

void MemberAndPointersD::FUN_1411257f0()
{
	FUN_140861d80(&m_member);
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1411257f0

// @f4 0x141125840
namespace f4m_141125840 {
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

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// Tears down the member at +0x30 through FUN_140861d80, then releases the pointers at +0x20 and +0x18.
struct PointerPairWithMember
{
	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	NiPointer<NiRefObject> m_first;   // 18
	NiPointer<NiRefObject> m_second;  // 20
	void*                  unk28;     // 28
	MemberAt30             m_member;  // 30

	void FUN_141125840();
};

void PointerPairWithMember::FUN_141125840()
{
	FUN_140861d80(&m_member);
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141125840

// @f4 0x141125890
namespace f4m_141125890 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_1411367e0(void* object);

void FUN_141125890(void* object) {
    PointerArray* children = FUN_1411367e0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141125890

// @f4 0x1411258f0
namespace f4m_1411258f0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1411258f0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1411258f0

// @f4 0x141125950
namespace f4m_141125950 {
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

// Four reference-counted pointers; FUN_141125950 releases them last to first.
struct PointerQuad
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08
	NiPointer<NiRefObject> m_third;   // 10
	NiPointer<NiRefObject> m_fourth;  // 18

	void FUN_141125950();
};

void PointerQuad::FUN_141125950()
{
	m_fourth.Release();
	m_third.Release();
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141125950

// @f4 0x1411259c0
namespace f4m_1411259c0 {
class Counted {
public:
    virtual void V00();
    virtual void DeleteThis();
    int32_t refCount;
};

class Listener {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void Apply(void* target);

    uint64_t unk08;
    uint32_t offset;
};

struct SingletonArray_1411367e0 {
    Listener** data;
    uint64_t capacity;
    uint32_t size;
};

SingletonArray_1411367e0* GetSingletonArray_1411367e0();

class CombatBehaviorContextFlankingMovement {
public:
    Counted* owner;
    ~CombatBehaviorContextFlankingMovement();
};

// src: PC_PDB_2019 0x1411259c0
CombatBehaviorContextFlankingMovement::~CombatBehaviorContextFlankingMovement()
{
    CombatBehaviorContextFlankingMovement* self = this;
    Counted* old = self->owner;
    if (old) {
        uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
        if (remaining == 0)
            old->DeleteThis();
    }
    SingletonArray_1411367e0* array = GetSingletonArray_1411367e0();
    uint32_t count = array->size;
    if (count) {
        uint32_t i = 0;
        while (i < array->size) {
            {
                Listener* l = array->data[i];
                l->Apply((uint8_t*)self + l->offset);
                ++i;
            }
        }
    }
}
}   // namespace f4m_1411259c0

// @f4 0x141125a30
namespace f4m_141125a30 {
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

// Three reference-counted pointers; FUN_141125a30 releases them last to first.
struct PointerTriple
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08
	NiPointer<NiRefObject> m_third;   // 10

	void FUN_141125a30();
};

void PointerTriple::FUN_141125a30()
{
	m_third.Release();
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141125a30

// @f4 0x141125a90
namespace f4m_141125a90 {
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

// Four reference-counted pointers; FUN_141125a90 releases them last to first.
struct PointerQuadB
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08
	NiPointer<NiRefObject> m_third;   // 10
	NiPointer<NiRefObject> m_fourth;  // 18

	void FUN_141125a90();
};

void PointerQuadB::FUN_141125a90()
{
	m_fourth.Release();
	m_third.Release();
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141125a90

// @f4 0x141125b00
namespace f4m_141125b00 {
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

// Two reference-counted pointers; FUN_141125b00 releases both, the second first.
struct PointerPair
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void FUN_141125b00();
};

void PointerPair::FUN_141125b00()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141125b00

// @f4 0x141125b50
namespace f4m_141125b50 {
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

// Two reference-counted pointers at +0x00 and +0x10; FUN_141125b50 releases both, the second first.
struct SpacedPointerPair
{
	NiPointer<NiRefObject> m_first;   // 00
	void*                  unk08;     // 08
	NiPointer<NiRefObject> m_second;  // 10

	void FUN_141125b50();
};

void SpacedPointerPair::FUN_141125b50()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141125b50

// @f4 0x141125c00
namespace f4m_141125c00 {
// src: reasoned — resource-holder destructor releasing two shared fields (lock dec + virtual release slot 1)
struct Res141125c00f {
    virtual void slot0() {}
    virtual void slot1() {}
    volatile long ref;   // +0x08
};

struct Holder141125c00f {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    Res141125c00f* a28;   // +0x28
    Res141125c00f* a30;   // +0x30
};

void FUN_141125c00(Holder141125c00f* self)
{
    Res141125c00f* r = self->a30;
    if (r) {
        long v = _InterlockedDecrement(&r->ref);
        if (v == 0) r->slot1();
    }
    r = self->a28;
    if (r) {
        long v = _InterlockedDecrement(&r->ref);
        if (v == 0) r->slot1();
    }
}
}   // namespace f4m_141125c00

// @f4 0x141125c50
namespace f4m_141125c50 {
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

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// Tears down the member at +0x30 through FUN_140861d80, then releases the pointers at +0x20 and +0x18.
struct MemberAndPointersB
{
	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	NiPointer<NiRefObject> m_first;   // 18
	NiPointer<NiRefObject> m_second;  // 20
	void*                  unk28;     // 28
	MemberAt30             m_member;  // 30

	void FUN_141125c50();
};

void MemberAndPointersB::FUN_141125c50()
{
	FUN_140861d80(&m_member);
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141125c50

// @f4 0x141125ca0
namespace f4m_141125ca0 {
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

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// Tears down the member at +0x30 through FUN_140861d80, then releases the pointers at +0x20 and +0x18.
struct MemberAndPointersC
{
	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	NiPointer<NiRefObject> m_first;   // 18
	NiPointer<NiRefObject> m_second;  // 20
	void*                  unk28;     // 28
	MemberAt30             m_member;  // 30

	void FUN_141125ca0();
};

void MemberAndPointersC::FUN_141125ca0()
{
	FUN_140861d80(&m_member);
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141125ca0

// @f4 0x141125cf0
namespace f4m_141125cf0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141125cf0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141125cf0

// @f4 0x141125d30
namespace f4m_141125d30 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141125d30(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141125d30

// @f4 0x141125d70
namespace f4m_141125d70 {
// Reference-counted object held by a record. The count sits at offset 8, after the vtable pointer; the
// object destroys itself through its second virtual slot when the count reaches zero.
struct RecordTarget {
    virtual void Slot0();
    virtual void Destroy();
    uint32_t refCount;
};

// Record of two 8-byte fields, a 2-byte field, three 4-byte fields and a reference-counted target.
struct Record {
    uint64_t first;
    uint64_t second;
    uint16_t small;
    uint16_t field_12;
    uint32_t field_14;
    uint32_t third;
    uint32_t fourth;
    uint32_t fifth;
    uint32_t field_24;
    RecordTarget* target;
};

// Copy-assigns a record: copies the value fields, then retains the new target before releasing the old one.
Record* FUN_141125d70(Record* destination, const Record* source) {
    destination->first = source->first;
    destination->second = source->second;
    destination->small = source->small;
    destination->third = source->third;
    destination->fourth = source->fourth;
    destination->fifth = source->fifth;
    RecordTarget* previous = destination->target;
    RecordTarget* next = source->target;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(reinterpret_cast<long*>(&next->refCount));
        }
        destination->target = next;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            previous->Destroy();
        }
    }
    return destination;
}
}   // namespace f4m_141125d70

// @f4 0x141125de0
namespace f4m_141125de0 {
// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class CombatPathingGoalPolicyFlank;
struct CombatTargetLocationSearch;
struct CombatFlankingSearchData;

class CombatPathingGoalPolicyFlank
{
public:
    // src: PC_PDB_2019 0x141125de0
    CombatPathingGoalPolicyFlank& operator=(const CombatPathingGoalPolicyFlank&);

    uint64_t unknown000;
    uint64_t unknown008;
    uint16_t unknown010;
    uint8_t unknown012[0x6];
    uint32_t unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint8_t unknown024[0x4];
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
    NiPointer<CombatFlankingSearchData> spSearchData;
};

struct CombatTargetLocationSearch : NiRefObject
{
};

struct CombatFlankingSearchData : NiRefObject
{
};

// src: PC_PDB_2019 0x141125de0 (function name)
// src: PDB 1.10.155 (class names, member names, member types)
CombatPathingGoalPolicyFlank& CombatPathingGoalPolicyFlank::operator=(const CombatPathingGoalPolicyFlank& rhs)
{
    this->unknown000 = rhs.unknown000;
    this->unknown008 = rhs.unknown008;
    this->unknown010 = rhs.unknown010;
    this->unknown018 = rhs.unknown018;
    this->unknown01c = rhs.unknown01c;
    this->unknown020 = rhs.unknown020;
    this->spTargetLocationSearch = rhs.spTargetLocationSearch;
    this->spSearchData = rhs.spSearchData;
    return *this;
}
}   // namespace f4m_141125de0

// @f4 0x141125ed0
namespace f4m_141125ed0 {
void FUN_14111c840(void* apThis);

void* FUN_141125ed0(void* apThis)
{
	FUN_14111c840(apThis);
	return apThis;
}
}   // namespace f4m_141125ed0
