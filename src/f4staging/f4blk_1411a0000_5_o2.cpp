// src/f4staging/f4blk_1411a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1411a5040
namespace f4m_1411a5040 {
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

// The member at +0x60, torn down by FUN_1424891c0 (its contents are not used here).
struct TornDownMember_1411a5040
{
	void* unk00;  // 00
};
void FUN_1424891c0(TornDownMember_1411a5040* a_member);

// An object with five reference-counted pointers at +0..+0x20 and a member at +0x60 with its own teardown.
struct TornDownObject_1411a5040
{
	NiPointer<NiRefObject>    m_object00;  // 00
	NiPointer<NiRefObject>    m_object08;  // 08
	NiPointer<NiRefObject>    m_object10;  // 10
	NiPointer<NiRefObject>    m_object18;  // 18
	NiPointer<NiRefObject>    m_object20;  // 20
	uint64_t                  unk28;       // 28
	uint64_t                  unk30;       // 30
	uint64_t                  unk38;       // 38
	uint64_t                  unk40;       // 40
	uint64_t                  unk48;       // 48
	uint64_t                  unk50;       // 50
	uint64_t                  unk58;       // 58
	TornDownMember_1411a5040  m_member;    // 60

	void FUN_1411a5040();
};

// The teardown written out in destructor order: the member at +0x60 first, then the pointers from +0x20 down to +0.
void TornDownObject_1411a5040::FUN_1411a5040()
{
	FUN_1424891c0(&m_member);
	m_object20.Release();
	m_object18.Release();
	m_object10.Release();
	m_object08.Release();
	m_object00.Release();
}
}   // namespace f4m_1411a5040

// @f4 0x1411a50d0
namespace f4m_1411a50d0 {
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

// Five reference-counted pointers; FUN_1411a50d0 releases them last to first.
struct PointerSet45270_1411a50d0
{
	NiPointer<NiRefObject> m_first;  // 00
	NiPointer<NiRefObject> m_second;  // 08
	NiPointer<NiRefObject> m_third;  // 10
	NiPointer<NiRefObject> m_fourth;  // 18
	NiPointer<NiRefObject> m_fifth;  // 20

	void FUN_1411a50d0();
};

void PointerSet45270_1411a50d0::FUN_1411a50d0()
{
	m_fifth.Release();
	m_fourth.Release();
	m_third.Release();
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1411a50d0

// @f4 0x1411a51a0
namespace f4m_1411a51a0 {
struct OwnedObject;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);
void FUN_14251f7e0(void* object);
void FUN_141b10fc0(void* array);
void FUN_141b11250(void* array);

struct RefCounted80_1411a51a0
{
    virtual void unk00(int flags);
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
    long refCount;              
};

struct RefCounted70_1411a51a0
{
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
    long refCount;              
};

struct ArrayHolder_1411a51a0
{
    uint64_t unk00;
    uint64_t unk08;
    RefCounted80_1411a51a0* unk10;
    BSTArrayHeapAllocator allocator;   
    BSTArrayBase arrayBase;            
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    RefCounted70_1411a51a0* unk48;
};

void FUN_1411a51a0(ArrayHolder_1411a51a0* holder)
{
    RefCounted70_1411a51a0* ref70 = holder->unk48;
    if (ref70 != 0)
    {
        if (_InterlockedDecrement(&ref70->refCount) == 0)
        {
            FUN_14251f7e0(ref70);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)ref70, 0);
        }
    }

    if (holder->allocator.data != 0)
    {
        holder->allocator.Deallocate();
        holder->arrayBase.size = 0;
    }

    FUN_141b10fc0(&holder->arrayBase);
    FUN_141b11250(&holder->allocator);

    RefCounted80_1411a51a0* ref80 = holder->unk10;
    if (ref80 != 0)
    {
        if (_InterlockedDecrement(&ref80->refCount) == 0)
            ref80->unk00(1);
    }
}
}   // namespace f4m_1411a51a0

// @f4 0x1411a5250
namespace f4m_1411a5250 {
extern "C" void FUN_14251f7e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool a);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1411a5250 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x10];
    void* unk28;
};

struct RefCounted_1411a5250 {
    uint8_t unk00[0x70];
    volatile long refCount;
};

struct RefCounted2_1411a5250 {
    uint8_t unk00[0x80];
    volatile long refCount;
};

extern "C" void FUN_1411a5250(Cls_1411a5250* self)
{
    void* rdi = self->unk28;
    if (rdi != nullptr) {
        RefCounted_1411a5250* rc = reinterpret_cast<RefCounted_1411a5250*>(rdi);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            FUN_14251f7e0(rdi);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
        }
    }
    void* rcx = self->unk10;
    if (rcx != nullptr) {
        RefCounted2_1411a5250* rc2 = reinterpret_cast<RefCounted2_1411a5250*>(rcx);
        if (_InterlockedDecrement(&rc2->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
}
}   // namespace f4m_1411a5250

// @f4 0x1411a52f0
namespace f4m_1411a52f0 {
extern "C" void FUN_14251f7e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_1411a52f0 {
    uint8_t unk00[0x70];
    volatile long refCount;
};

struct Cls_1411a52f0 {
    RefCounted_1411a52f0* ptr;
};

extern "C" Cls_1411a52f0* FUN_1411a52f0(Cls_1411a52f0* self, Cls_1411a52f0* other)
{
    RefCounted_1411a52f0* rax = other->ptr;
    RefCounted_1411a52f0* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&rdi->refCount) == 0) {
                FUN_14251f7e0(rdi);
                if (DAT_1438cce00 != 2U) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_1411a52f0

// @f4 0x1411a5370
namespace f4m_1411a5370 {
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

// A record assigned field by field: an 8-byte value, a reference-counted pointer at +8, two 8-byte values, a 16-bit
// value, three 32-bit values from +0x28 and one at +0x38 (the 16-bit and 32-bit values at +0x22, +0x24 and +0x34 are
// not copied by this function).
struct CopiedRecord_1411a5370
{
	uint64_t               unk00;     // 00
	NiPointer<NiRefObject> m_object;  // 08
	uint64_t               unk10;     // 10
	uint64_t               unk18;     // 18
	uint16_t               unk20;     // 20
	uint16_t               unk22;     // 22 (not copied)
	uint32_t               unk24;     // 24 (not copied)
	uint32_t               unk28;     // 28
	uint32_t               unk2C;     // 2C
	uint32_t               unk30;     // 30
	uint32_t               unk34;     // 34 (not copied)
	uint32_t               unk38;     // 38

	CopiedRecord_1411a5370& FUN_1411a5370(const CopiedRecord_1411a5370& a_other);
};

// The assignment: the copied fields in order, the pointer by a counted assignment written out (take a reference on
// the new object, store it, drop the old one), and *this returned.
CopiedRecord_1411a5370& CopiedRecord_1411a5370::FUN_1411a5370(const CopiedRecord_1411a5370& a_other)
{
	unk00 = a_other.unk00;
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_other.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	unk10 = a_other.unk10;
	unk18 = a_other.unk18;
	unk20 = a_other.unk20;
	unk28 = a_other.unk28;
	unk2C = a_other.unk2C;
	unk30 = a_other.unk30;
	unk38 = a_other.unk38;
	return *this;
}
}   // namespace f4m_1411a5370

// @f4 0x1411a53f0
namespace f4m_1411a53f0 {
extern "C" void FUN_1411a52f0(void* dst, void* src);

struct Cls_1411a53f0 {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c[4];
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint8_t unk24[4];
    uint8_t unk28[0x58];
};

struct RefCounted_1411a53f0 {
    uint8_t unk00[0x80];
    volatile long refCount;
};

extern "C" Cls_1411a53f0* FUN_1411a53f0(Cls_1411a53f0* self, Cls_1411a53f0* other)
{
    self->unk00 = other->unk00;
    self->unk08 = other->unk08;
    void* rax = other->unk10;
    void* rcx = self->unk10;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_1411a53f0*>(rax)->refCount);
        }
        self->unk10 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1411a53f0*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    self->unk18 = other->unk18;
    self->unk1c = other->unk1c;
    self->unk20 = other->unk20;
    FUN_1411a52f0(&self->unk28, &other->unk28);
    return self;
}
}   // namespace f4m_1411a53f0

// @f4 0x1411a5550
namespace f4m_1411a5550 {
// src: reasoned from the primary and secondary deleting destructor slots
struct PathingRequestCreator
{
    virtual void* FUN_1411a5a30(unsigned int flags) = 0;
};

struct PathingRequestRegistration
{
    virtual void* FUN_1411a5a30(unsigned int flags) = 0;
};

// src: RTTI AutoRegisterCombatPathingRequestGeneric
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

template <class GoalPolicy, class SearchPolicy, class Destination>
class AutoRegisterCombatPathingRequestGeneric : public PathingRequestCreator, public PathingRequestRegistration
{
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual void* FUN_1411a5a30(unsigned int flags);
};

template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
    CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>::AutoRegisterCombatPathingRequestGeneric();
}   // namespace f4m_1411a5550

// @f4 0x1411a555c
namespace f4m_1411a555c {
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a555c {
    virtual ~PrimaryBase_1411a555c();
    char pad[0x8];
};

struct SecondaryBase_1411a555c {
    virtual ~SecondaryBase_1411a555c();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a555c, public SecondaryBase_1411a555c {
public:
    // src: RTTI 0x1411a555c
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a555c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a555c<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a555c

// @f4 0x1411a5568
namespace f4m_1411a5568 {
// src: RTTI for the search request registration and its base classes.
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
class BSPathingRequest;
class CombatPathingRequestBuilder;

template <class Goal, class Search>
class CombatPathingRequestGeneric;

template <class Request, class Base, int Type>
class AutoRegisterSmartPtrDerivedPathingType {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType();

private:
    // src: reasoned registration links from the primary base size.
    AutoRegisterSmartPtrDerivedPathingType* previous;
    AutoRegisterSmartPtrDerivedPathingType* next;
};

template <class Request, class Builder>
class AutoRegisterPathBuilderFactory {
public:
    virtual ~AutoRegisterPathBuilderFactory();
};

// src: RTTI AutoRegisterCombatPathingRequestGeneric, secondary deleting destructor.
template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric
    : public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<Goal, Search>, BSPathingRequest, 64>,
      public AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<Goal, Search>, CombatPathingRequestBuilder> {
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual ~AutoRegisterCombatPathingRequestGeneric() {}
};

template class AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearch,
                                                       CombatPathingSearchPolicyStandard,
                                                       CombatPathDestinationNone>;
}   // namespace f4m_1411a5568

// @f4 0x1411a5574
namespace f4m_1411a5574 {
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a5574 {
    virtual ~PrimaryBase_1411a5574();
    char pad[0x18];
};

struct SecondaryBase_1411a5574 {
    virtual ~SecondaryBase_1411a5574();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a5574, public SecondaryBase_1411a5574 {
public:
    // src: RTTI 0x1411a5574
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a5574() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a5574<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a5574

// @f4 0x1411a5580
namespace f4m_1411a5580 {
// src: RTTI, combat pathing registration classes
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
class CombatPath;
class CombatCoveredPath;
template<class Path> class CombatSharedPathT;
template<class Goal, class Search> class CombatPathRequestGeneric;
template<class Path, class Request, class Destination> class CombatPathT;

template<class Object>
class AutoRegisterCombatObject
{
public:
    virtual Object* Create();
};

template<class Goal, class Search> class CombatPathingRequestGeneric;
class BSPathingRequest;
class CombatPathingRequestBuilder;

template<class Request, class Base, int Type>
class AutoRegisterSmartPtrDerivedPathingType
{
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType();
};

template<class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    virtual Builder* Create();
};

template<class Goal, class Search, class Destination>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>,
    CombatPathRequestGeneric<Goal, Search>, Destination> >
{
public:
    virtual ~AutoRegisterCombatObject();
};

// src: RTTI, AutoRegisterCombatPathingRequestGeneric
template<class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric :
    public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<Goal, Search>, BSPathingRequest, 64>,
    public AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<Goal, Search>, CombatPathingRequestBuilder>,
    public AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<Goal, Search>, Destination> >,
    public AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<Goal, Search>, Destination> >,
    public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<Goal, Search>, Destination> >,
    public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<Goal, Search>, Destination> >
{
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearch,
    CombatPathingSearchPolicyStandard, CombatPathDestinationNone>::AutoRegisterCombatPathingRequestGeneric();
}   // namespace f4m_1411a5580

// @f4 0x1411a558c
namespace f4m_1411a558c {
// src: PC_PDB_2019 0x1411a5ab0
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

// src: reasoned from the secondary destructor and the size of the primary base
struct RegistrationBase
{
    virtual ~RegistrationBase();
};

struct RequestRegistration
{
    virtual ~RequestRegistration();
};

// src: RTTI 0x1411a558c
// The secondary base shares the complete object's deleting destructor.
template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric : public RegistrationBase, public RequestRegistration
{
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual ~AutoRegisterCombatPathingRequestGeneric() {}
};

template class AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
    CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>;
}   // namespace f4m_1411a558c

// @f4 0x1411a5598
namespace f4m_1411a5598 {
// src: RTTI, registration bases of AutoRegisterCombatPathingRequestGeneric
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;
class BSPathingRequest;
class CombatPathingRequestBuilder;

template <class Goal, class Search>
class CombatPathingRequestGeneric;

template <class Request, class Base, int Capacity>
class AutoRegisterSmartPtrDerivedPathingType
{
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType();
    AutoRegisterSmartPtrDerivedPathingType* next;  // src: reasoned registration link
};

template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    virtual ~AutoRegisterPathBuilderFactory();
};

template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric :
    public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<Goal, Search>, BSPathingRequest, 64>,
    public AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<Goal, Search>, CombatPathingRequestBuilder>
{
public:
    virtual ~AutoRegisterCombatPathingRequestGeneric() {}
};

// src: PC_PDB_2019 0x1411a5ab0
// The path builder factory shares its deleting destructor with the primary base.
template class AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
    CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>;
}   // namespace f4m_1411a5598

// @f4 0x1411a55a4
namespace f4m_1411a55a4 {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase_1411a55a4 {
    virtual ~PrimaryBase_1411a55a4();
    char pad[0x10];
};

struct SecondaryBase_1411a55a4 {
    virtual ~SecondaryBase_1411a55a4();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a55a4, public SecondaryBase_1411a55a4 {
public:
    // src: RTTI 0x1411a55a4
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a55a4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a55a4<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace f4m_1411a55a4

// @f4 0x1411a55b0
namespace f4m_1411a55b0 {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase_1411a55b0 {
    virtual ~PrimaryBase_1411a55b0();
    char pad[0x18];
};

struct SecondaryBase_1411a55b0 {
    virtual ~SecondaryBase_1411a55b0();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a55b0, public SecondaryBase_1411a55b0 {
public:
    // src: RTTI 0x1411a55b0
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a55b0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a55b0<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace f4m_1411a55b0

// @f4 0x1411a55bc
namespace f4m_1411a55bc {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase_1411a55bc {
    virtual ~PrimaryBase_1411a55bc();
    char pad[0x20];
};

struct SecondaryBase_1411a55bc {
    virtual ~SecondaryBase_1411a55bc();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a55bc, public SecondaryBase_1411a55bc {
public:
    // src: RTTI 0x1411a55bc
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a55bc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a55bc<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace f4m_1411a55bc

// @f4 0x1411a55c8
namespace f4m_1411a55c8 {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a55c8 {
    virtual ~PrimaryBase_1411a55c8();
};

struct SecondaryBase_1411a55c8 {
    virtual ~SecondaryBase_1411a55c8();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a55c8, public SecondaryBase_1411a55c8 {
public:
    // src: RTTI 0x1411a55c8
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a55c8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a55c8<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a55c8

// @f4 0x1411a55d4
namespace f4m_1411a55d4 {
// src: RTTI, SearchWander registration and its pathing interfaces.
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
class BSPathingRequest;
class CombatPathingRequestBuilder;

template <class Goal, class Search>
class CombatPathingRequestGeneric;

template <class Request, class Base, int Type>
class AutoRegisterSmartPtrDerivedPathingType {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType();

    // src: Inferred registration link from the secondary base position.
    AutoRegisterSmartPtrDerivedPathingType* next;
};

template <class Request, class Builder>
class AutoRegisterPathBuilderFactory {
public:
    virtual ~AutoRegisterPathBuilderFactory();
};

// src: RTTI, secondary deleting destructor for the SearchWander registration.
template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric
    : public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<Goal, Search>, BSPathingRequest, 64>,
      public AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<Goal, Search>, CombatPathingRequestBuilder> {
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander,
                                                        CombatPathingSearchPolicyStandard,
                                                        CombatPathDestinationNone>::AutoRegisterCombatPathingRequestGeneric();
}   // namespace f4m_1411a55d4

// @f4 0x1411a55e0
namespace f4m_1411a55e0 {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a55e0 {
    virtual ~PrimaryBase_1411a55e0();
    char pad[0x10];
};

struct SecondaryBase_1411a55e0 {
    virtual ~SecondaryBase_1411a55e0();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a55e0, public SecondaryBase_1411a55e0 {
public:
    // src: RTTI 0x1411a55e0
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a55e0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a55e0<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a55e0

// @f4 0x1411a55ec
namespace f4m_1411a55ec {
// src: RTTI, registration classes and policy types
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
class BSPathingRequest;
class CombatPathingRequestBuilder;
class CombatPath;
class CombatCoveredPath;
template <class Goal, class Search> class CombatPathingRequestGeneric;
template <class Goal, class Search> class CombatPathRequestGeneric;
template <class Path, class Request, class Destination> class CombatPathT;
template <class Path> class CombatSharedPathT;

template <class Request, class Base, int Capacity>
class AutoRegisterSmartPtrDerivedPathingType {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType();
};

template <class Request, class Builder>
class AutoRegisterPathBuilderFactory {
public:
    virtual ~AutoRegisterPathBuilderFactory();
};

template <class T>
class AutoRegisterCombatObject {
public:
    virtual ~AutoRegisterCombatObject();
};

// src: reasoned layout of the registrations preceding the shared path creator
template <class Goal, class Search, class Destination>
class PathingRegistrations :
    public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<Goal, Search>, BSPathingRequest, 64> {
    AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<Goal, Search>, CombatPathingRequestBuilder> builder;
    AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<Goal, Search>, Destination> > path;
    AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<Goal, Search>, Destination> > coveredPath;
};

// src: RTTI, secondary virtual destructor of the shared path registration
template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric :
    public PathingRegistrations<Goal, Search, Destination>,
    public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<Goal, Search>, Destination> > {
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual ~AutoRegisterCombatPathingRequestGeneric() {}
};

// src: PC_PDB_2019 0x1411a55ec
// The suggested smart pointer name conflicts with the destructor slot identified by RTTI.
template class AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander,
    CombatPathingSearchPolicyStandard, CombatPathDestinationNone>;
}   // namespace f4m_1411a55ec

// @f4 0x1411a55f8
namespace f4m_1411a55f8 {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a55f8 {
    virtual ~PrimaryBase_1411a55f8();
    char pad[0x20];
};

struct SecondaryBase_1411a55f8 {
    virtual ~SecondaryBase_1411a55f8();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a55f8, public SecondaryBase_1411a55f8 {
public:
    // src: RTTI 0x1411a55f8
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a55f8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a55f8<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a55f8

// @f4 0x1411a5604
namespace f4m_1411a5604 {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase_1411a5604 {
    virtual ~PrimaryBase_1411a5604();
};

struct SecondaryBase_1411a5604 {
    virtual ~SecondaryBase_1411a5604();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase_1411a5604, public SecondaryBase_1411a5604 {
public:
    // src: RTTI 0x1411a5604
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable_1411a5604() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a5604<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace f4m_1411a5604

// @f4 0x1411a5610
namespace f4m_1411a5610 {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase_1411a5610 {
    virtual ~PrimaryBase_1411a5610();
    char pad[0x8];
};

struct SecondaryBase_1411a5610 {
    virtual ~SecondaryBase_1411a5610();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase_1411a5610, public SecondaryBase_1411a5610 {
public:
    // src: RTTI 0x1411a5610
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable_1411a5610() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a5610<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace f4m_1411a5610

// @f4 0x1411a561c
namespace f4m_1411a561c {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase_1411a561c {
    virtual ~PrimaryBase_1411a561c();
    char pad[0x10];
};

struct SecondaryBase_1411a561c {
    virtual ~SecondaryBase_1411a561c();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase_1411a561c, public SecondaryBase_1411a561c {
public:
    // src: RTTI 0x1411a561c
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable_1411a561c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a561c<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace f4m_1411a561c

// @f4 0x1411a5628
namespace f4m_1411a5628 {
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a5628 {
    virtual ~PrimaryBase_1411a5628();
};

struct SecondaryBase_1411a5628 {
    virtual ~SecondaryBase_1411a5628();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase_1411a5628, public SecondaryBase_1411a5628 {
public:
    // src: RTTI 0x1411a5628
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable_1411a5628() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a5628<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a5628

// @f4 0x1411a5634
namespace f4m_1411a5634 {
// src: RTTI for the four registration bases and their path types
class CombatPath;
class CombatCoveredPath;
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

template <class Path> class CombatSharedPathT;
template <class Goal, class Search> class CombatPathRequestGeneric;
template <class Path, class Request, class Destination> class CombatPathT;

template <class T>
class AutoRegisterCombatObject
{
public:
    virtual ~AutoRegisterCombatObject();
};


// src: RTTI for the path and covered path registrations
template <class Request, class Destination>
class PathRegistrations : public AutoRegisterCombatObject<CombatPathT<CombatPath, Request, Destination> >
{
    AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, Request, Destination> > coveredPath;
};

// src: RTTI for the shared path registration base
template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGenericPath :
    public PathRegistrations<CombatPathRequestGeneric<Goal, Search>, Destination>,
    public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>,
        CombatPathRequestGeneric<Goal, Search>, Destination> >
{
public:
    AutoRegisterCombatPathingRequestGenericPath() {}
    virtual ~AutoRegisterCombatPathingRequestGenericPath() {}

private:
    AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>,
        CombatPathRequestGeneric<Goal, Search>, Destination> > sharedCoveredPath;
};

// src: RTTI 0x1411a5634
template class AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicySearch,
    CombatPathingSearchPolicyStandard, CombatPathDestinationNone>;
}   // namespace f4m_1411a5634

// @f4 0x1411a5640
namespace f4m_1411a5640 {
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a5640 {
    virtual ~PrimaryBase_1411a5640();
    char pad[0x10];
};

struct SecondaryBase_1411a5640 {
    virtual ~SecondaryBase_1411a5640();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase_1411a5640, public SecondaryBase_1411a5640 {
public:
    // src: RTTI 0x1411a5640
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable_1411a5640() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a5640<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a5640

// @f4 0x1411a564c
namespace f4m_1411a564c {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a564c {
    virtual ~PrimaryBase_1411a564c();
};

struct SecondaryBase_1411a564c {
    virtual ~SecondaryBase_1411a564c();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase_1411a564c, public SecondaryBase_1411a564c {
public:
    // src: RTTI 0x1411a564c
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable_1411a564c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a564c<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a564c

// @f4 0x1411a5658
namespace f4m_1411a5658 {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a5658 {
    virtual ~PrimaryBase_1411a5658();
    char pad[0x8];
};

struct SecondaryBase_1411a5658 {
    virtual ~SecondaryBase_1411a5658();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase_1411a5658, public SecondaryBase_1411a5658 {
public:
    // src: RTTI 0x1411a5658
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable_1411a5658() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a5658<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a5658

// @f4 0x1411a5670
namespace f4m_1411a5670 {
class CombatObjectBase;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Destroy the combat object factory and release its storage when requested.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_1411a5670(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace f4m_1411a5670

// @f4 0x1411a56c0
namespace f4m_1411a56c0 {
// Deleting destructor of the auto-registering combat object for covered shared paths (search goal, standard search,
// no destination): resets the object to the creator interface and frees it when asked to.  src: RTTI (class names)

class CombatObjectBase;                    // src: RTTI
class CombatCoveredPath;                   // src: RTTI
class CombatPathingGoalPolicySearch;       // src: RTTI
class CombatPathingSearchPolicyStandard;   // src: RTTI
class CombatPathDestinationNone;           // src: RTTI

template <class Path>
class CombatSharedPathT;  // src: RTTI

template <class Goal, class Search>
class CombatPathRequestGeneric;  // src: RTTI

template <class Path, class Request, class Destination>
class CombatPathT;  // src: RTTI

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void FUN_141b0f2e0(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

template <class Base>
class IBSTCreator  // src: RTTI
{
public:
	virtual ~IBSTCreator() {}
};

template <class T>
class AutoRegisterCombatObject : public IBSTCreator<CombatObjectBase>  // src: RTTI
{
public:
	AutoRegisterCombatObject() {}

	static void operator delete(void* a_memory)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(a_memory, false);
	}
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                                              CombatPathRequestGeneric<CombatPathingGoalPolicySearch,
                                                                       CombatPathingSearchPolicyStandard>,
                                              CombatPathDestinationNone> >::AutoRegisterCombatObject();
}   // namespace f4m_1411a56c0

// @f4 0x1411a5710
namespace f4m_1411a5710 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411a5710(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1411a5710(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411a5710

// @f4 0x1411a5760
namespace f4m_1411a5760 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411a5760(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1411a5760(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411a5760

// @f4 0x1411a57b0
namespace f4m_1411a57b0 {
class CombatObjectBase;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

template<class Object>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_1411a57b0(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
            ReleaseMemory(this);
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace f4m_1411a57b0

// @f4 0x1411a5800
namespace f4m_1411a5800 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411a5800(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1411a5800(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411a5800

// @f4 0x1411a5850
namespace f4m_1411a5850 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411a5850(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1411a5850(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411a5850

// @f4 0x1411a58a0
namespace f4m_1411a58a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411a58a0(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1411a58a0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411a58a0

// @f4 0x1411a58f0
namespace f4m_1411a58f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411a58f0(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1411a58f0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411a58f0

// @f4 0x1411a5940
namespace f4m_1411a5940 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411a5940(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1411a5940(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411a5940

// @f4 0x1411a5990
namespace f4m_1411a5990 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411a5990(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1411a5990(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411a5990

// @f4 0x1411a59e0
namespace f4m_1411a59e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411a59e0(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1411a59e0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411a59e0

// @f4 0x1411a5a30
namespace f4m_1411a5a30 {
extern "C" {
    extern void* DAT_142c69d00[];
    extern void* DAT_142c69d18[];
    extern void* DAT_142d096b8[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

struct _1411a5a30_Creators {
    void* v0;
    void* v1;
    void* v2;
    void* v3;
    void* v4;
    void* v5;
    // Restores factory base vtables and optionally frees object memory.
    // src: RTTI
    void* ScalarDtor_1411a5a30(uint32_t flags);
};

void* _1411a5a30_Creators::ScalarDtor_1411a5a30(uint32_t flags) {
    v5 = DAT_142d096b8;
    v4 = DAT_142d096b8;
    v3 = DAT_142d096b8;
    v2 = DAT_142d096b8;
    v1 = DAT_142c69d00;
    v0 = DAT_142c69d18;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1411a5a30

// @f4 0x1411a5ab0
namespace f4m_1411a5ab0 {
// Vftables installed into the object at construction, bound by their addresses.
// src: RTTI symbols in the executable
extern "C" char DAT_142d096b8[];   // ??_7?$IBSTCreator@VCombatObjectBase@@@@6B@
extern "C" char DAT_142c69d00[];   // ??_7IPathBuilderFactoryBase@@6B@
extern "C" char DAT_142c69d18[];   // ??_7?$IBSTCreator@VBSPathingRequest@@@@6B@

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980[];

// src: shared symbol map (registered by address)
extern "C" void FUN_141b0f450(void* manager, void* flag);
extern "C" void FUN_141b0f2e0(void* manager, void* self, void* arg);

// Object under construction: inherited vftable pointers of the auto-registering
// combat pathing request factory.  src: RTTI (class layout)
struct AutoRegisterCombatPathingRequestGeneric {
    void* vft0;
    void* vft1;
    void* vft2;
    void* vft3;
    void* vft4;
    void* vft5;
};

// AutoRegisterCombatPathingRequestGeneric<...Search...>, virtual function slot 0.
// src: RTTI (owner name)
void* FUN_1411a5ab0(AutoRegisterCombatPathingRequestGeneric* self, uint8_t registerNow)
{
    self->vft5 = &DAT_142d096b8;
    self->vft4 = &DAT_142d096b8;
    self->vft3 = &DAT_142d096b8;
    self->vft2 = &DAT_142d096b8;
    self->vft1 = &DAT_142c69d00;
    self->vft0 = &DAT_142c69d18;

    if (registerNow & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, nullptr);
    }
    return self;
}
}   // namespace f4m_1411a5ab0

// @f4 0x1411a5b30
namespace f4m_1411a5b30 {
extern "C" {
    extern void* DAT_142c69d00[];
    extern void* DAT_142c69d18[];
    extern void* DAT_142d096b8[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

struct _1411a5b30_Creators {
    void* v0;
    void* v1;
    void* v2;
    void* v3;
    void* v4;
    void* v5;
    // Restores factory base vtables and optionally frees object memory.
    // src: RTTI
    void* ScalarDtor_1411a5b30(uint32_t flags);
};

void* _1411a5b30_Creators::ScalarDtor_1411a5b30(uint32_t flags) {
    v5 = DAT_142d096b8;
    v4 = DAT_142d096b8;
    v3 = DAT_142d096b8;
    v2 = DAT_142d096b8;
    v1 = DAT_142c69d00;
    v0 = DAT_142c69d18;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1411a5b30

// @f4 0x1411a5bb0
namespace f4m_1411a5bb0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct MultiBaseObject {
    void* baseVtable0;
    void* baseVtable1;
    void* baseVtable2;
    void* baseVtable3;
};

// Resets the vtable pointers of the four bases to the base vtable, then frees the object when the low flag bit is set.
void* FUN_1411a5bb0(MultiBaseObject* object, uint32_t flags)
{
    object->baseVtable3 = &DAT_142d096b8;
    object->baseVtable2 = &DAT_142d096b8;
    object->baseVtable1 = &DAT_142d096b8;
    object->baseVtable0 = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1411a5bb0

// @f4 0x1411a5c10
namespace f4m_1411a5c10 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct MultiBaseObject {
    void* baseVtable0;
    void* baseVtable1;
    void* baseVtable2;
    void* baseVtable3;
};

// Resets the vtable pointers of the four bases to the base vtable, then frees the object when the low flag bit is set.
void* FUN_1411a5c10(MultiBaseObject* object, uint32_t flags)
{
    object->baseVtable3 = &DAT_142d096b8;
    object->baseVtable2 = &DAT_142d096b8;
    object->baseVtable1 = &DAT_142d096b8;
    object->baseVtable0 = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1411a5c10

// @f4 0x1411a5c70
namespace f4m_1411a5c70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct CombatObjectCreatorSet {
    void* creatorVtable0;
    void* creatorVtable1;
    void* creatorVtable2;
    void* creatorVtable3;
};

// Resets the vtable pointers of the four creator bases to the base creator vtable, then frees the object when the low flag bit is set.
void* FUN_1411a5c70(CombatObjectCreatorSet* object, uint32_t flags)
{
    object->creatorVtable3 = &DAT_142d096b8;
    object->creatorVtable2 = &DAT_142d096b8;
    object->creatorVtable1 = &DAT_142d096b8;
    object->creatorVtable0 = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1411a5c70

// @f4 0x1411a5cd0
namespace f4m_1411a5cd0 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1411a5cd0

// @f4 0x1411a5d20
namespace f4m_1411a5d20 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411a5d20

// @f4 0x1411a5d70
namespace f4m_1411a5d70 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1411a5d70

// @f4 0x1411a5dc0
namespace f4m_1411a5dc0 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411a5dc0

// @f4 0x1411a5e10
namespace f4m_1411a5e10 {
extern const unsigned char DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void FUN_141b0f450(void* cbuffer, void* initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void* cbuffer, void* ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'  // src: PDB 1.10.155
void* FUN_1411a5e10(void* thisPtr, unsigned int shouldDeallocate)
{
    *reinterpret_cast<const void**>(thisPtr) = DAT_142d096b8;

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_1411a5e10

// @f4 0x1411a5e60
namespace f4m_1411a5e60 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411a5e60

// @f4 0x1411a5eb0
namespace f4m_1411a5eb0 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1411a5eb0

// @f4 0x1411a5f00
namespace f4m_1411a5f00 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411a5f00

// @f4 0x1411a5f50
namespace f4m_1411a5f50 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411a5f50

// @f4 0x1411a5fa0
namespace f4m_1411a5fa0 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411a5fa0

// @f4 0x1411a5ff0
namespace f4m_1411a5ff0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411a5ff0(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1411a5ff0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411a5ff0
