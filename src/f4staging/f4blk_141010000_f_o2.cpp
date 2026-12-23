// src/f4staging/f4blk_141010000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14101f4d0
namespace f4m_14101f4d0 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int FUN_14101f4d0()
{
    return 8;
}
}   // namespace f4m_14101f4d0

// @f4 0x14101f4e0
namespace f4m_14101f4e0 {
void FUN_14101e050();

void FUN_14101f4e0(void)
{
    FUN_14101e050();
    return;
}
}   // namespace f4m_14101f4e0

// @f4 0x14101f4f0
namespace f4m_14101f4f0 {
void FUN_14101e0e0();

void FUN_14101f4f0(void)
{
    FUN_14101e0e0();
    return;
}
}   // namespace f4m_14101f4f0

// @f4 0x14101f500
namespace f4m_14101f500 {
void FUN_14101e170();

void FUN_14101f500(void)
{
    FUN_14101e170();
    return;
}
}   // namespace f4m_14101f500

// @f4 0x14101f510
namespace f4m_14101f510 {
void FUN_14101e220();

void FUN_14101f510(void)
{
    FUN_14101e220();
    return;
}
}   // namespace f4m_14101f510

// @f4 0x14101f520
namespace f4m_14101f520 {
extern uint32_t DAT_145ad74f4, DAT_145ad74f0;
extern const char DAT_142d5a620[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoverSearchDebugData; caches the registered type ID.
uint32_t FUN_14101f520() {
    if (!(DAT_145ad74f4 & 1)) {
        DAT_145ad74f4 |= 1;
        return DAT_145ad74f0 = FUN_14108a550(DAT_142d5a620);
    }
    return DAT_145ad74f0;
}
}   // namespace f4m_14101f520

// @f4 0x14101f570
namespace f4m_14101f570 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

struct Actor
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

uint32_t FUN_14108a550(const char* className);

uint8_t* FUN_14101f570(Actor* object, uint32_t typeID)
{
    uint32_t cachedTypeID = DAT_145a5ce34;
    if ((cachedTypeID & 1) == 0)
    {
        DAT_145a5ce34 = cachedTypeID | 1;
        cachedTypeID = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = cachedTypeID;
    }
    else
    {
        cachedTypeID = DAT_145a5ce30;
    }
    if (cachedTypeID == typeID && object != NULL)
        return &object->unknown100;
    return NULL;
}
}   // namespace f4m_14101f570

// @f4 0x14101f5e0
namespace f4m_14101f5e0 {
extern "C" {
    extern uint32_t DAT_145a5ce34;
    extern uint32_t DAT_145a5ce30;
    uint32_t FUN_14108a550(const char* name);
}

struct _Base_14101f5e0 {
    uint8_t unk00[0xc8];
};

struct _Derived_14101f5e0 : _Base_14101f5e0 {
    uint32_t dummy;
};

// Looks up cached RTTI/type id for "CombatPathDestinationNone" and casts obj with offset adjustment.
// src: reasoned name
// src: RTTI
_Derived_14101f5e0* Cast_14101f5e0(void* obj, uint32_t typeId) {
    uint32_t guard = DAT_145a5ce34;
    uint32_t id;
    if (!(guard & 1)) {
        DAT_145a5ce34 = guard | 1;
        id = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = id;
    } else {
        id = DAT_145a5ce30;
    }
    return (id == typeId && obj) ? (_Derived_14101f5e0*)((uint8_t*)obj + 0xc8) : 0;
}
}   // namespace f4m_14101f5e0

// @f4 0x14101f650
namespace f4m_14101f650 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

struct Actor
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

uint32_t FUN_14108a550(const char* className);

uint8_t* FUN_14101f650(Actor* object, uint32_t typeId)
{
    uint32_t cachedTypeId;
    if ((DAT_145a5ce34 & 1) == 0)
    {
        DAT_145a5ce34 |= 1;
        cachedTypeId = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = cachedTypeId;
    }
    else
    {
        cachedTypeId = DAT_145a5ce30;
    }
    if (cachedTypeId == typeId && object != NULL)
        return &object->unknown0a8;
    return NULL;
}
}   // namespace f4m_14101f650

// @f4 0x14101f6c0
namespace f4m_14101f6c0 {
struct EmptyPathDestination
{
    // This query only needs the destination subobject's address.
};

struct PathRequest
{
    uint8_t requestHeader[0x70];
    EmptyPathDestination destination;
};

extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
uint32_t FUN_14108a550(const char* typeName);

inline uint32_t GetDestinationType()
{
    if ((DAT_145a5ce34 & 1) == 0)
    {
        DAT_145a5ce34 |= 1;
        const uint32_t type = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = type;
        return type;
    }
    return DAT_145a5ce30;
}

EmptyPathDestination* FUN_14101f6c0(PathRequest* request, uint32_t type)
{
    if (GetDestinationType() == type && request)
        return &request->destination;
    return 0;
}
}   // namespace f4m_14101f6c0

// @f4 0x14101f730
namespace f4m_14101f730 {
struct Actor
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

uint32_t FUN_14101df70(Actor* object, uint32_t typeId);

uint8_t* FUN_14101f730(Actor* object, uint32_t typeId)
{
    if (FUN_14101df70(object, typeId) == typeId && object != NULL)
        return &object->unknown0d0;
    return NULL;
}
}   // namespace f4m_14101f730

// @f4 0x14101f770
namespace f4m_14101f770 {
int FUN_14101df70(void* a1);

void* FUN_14101f770(void* a1, int a2)
{
    int result = FUN_14101df70(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_14101f770

// @f4 0x14101f7b0
namespace f4m_14101f7b0 {
int FUN_14101df70(void* a1);

void* FUN_14101f7b0(void* a1, int a2)
{
    int result = FUN_14101df70(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_14101f7b0

// @f4 0x14101f7f0
namespace f4m_14101f7f0 {
int FUN_14101df70(void* a1);

void* FUN_14101f7f0(void* a1, int a2)
{
    int result = FUN_14101df70(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_14101f7f0

// @f4 0x14101f830
namespace f4m_14101f830 {
void FUN_140872020();

void FUN_14101f830(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_14101f830

// @f4 0x14101f840
namespace f4m_14101f840 {
void FUN_1408720a0();

void FUN_14101f840(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_14101f840

// @f4 0x14101f850
namespace f4m_14101f850 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_14101f850() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_14101f850

// @f4 0x14101f890
namespace f4m_14101f890 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_14101f890() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_14101f890

// @f4 0x14101f8e0
namespace f4m_14101f8e0 {
// FUN_14101f8e0: qword getter at far offset 0xd0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_14101f8e0(void* self) { return *(long long*)((char*)self + 0xd0); }
}   // namespace f4m_14101f8e0

// @f4 0x14101f8f0
namespace f4m_14101f8f0 {
// FUN_14101f8f0: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_14101f8f0(void* self) { return *(long long*)((char*)self + 0x98); }
}   // namespace f4m_14101f8f0

// @f4 0x14101f900
namespace f4m_14101f900 {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* FUN_14101f900(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14101f900

// @f4 0x14101f910
namespace f4m_14101f910 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_14101f910(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14101f910

// @f4 0x14101f920
namespace f4m_14101f920 {
__int64 FUN_14101f920(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14101f920

// @f4 0x14101f930
namespace f4m_14101f930 {
// FUN_14101f930: qword getter at far offset 0xd0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_14101f930(void* self) { return *(long long*)((char*)self + 0xd0); }
}   // namespace f4m_14101f930

// @f4 0x14101f940
namespace f4m_14101f940 {
// FUN_14101f940: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_14101f940(void* self) { return *(long long*)((char*)self + 0x98); }
}   // namespace f4m_14101f940

// @f4 0x14101f950
namespace f4m_14101f950 {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* FUN_14101f950(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14101f950

// @f4 0x14101f960
namespace f4m_14101f960 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_14101f960(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14101f960

// @f4 0x14101f970
namespace f4m_14101f970 {
void FUN_14101df70();

void FUN_14101f970(void)
{
    FUN_14101df70();
    return;
}
}   // namespace f4m_14101f970

// @f4 0x14101f980
namespace f4m_14101f980 {
void FUN_14101df70();

void FUN_14101f980(void)
{
    FUN_14101df70();
    return;
}
}   // namespace f4m_14101f980

// @f4 0x14101f990
namespace f4m_14101f990 {
void FUN_14101df70();

void FUN_14101f990(void)
{
    FUN_14101df70();
    return;
}
}   // namespace f4m_14101f990

// @f4 0x14101f9a0
namespace f4m_14101f9a0 {
void FUN_14101df70();

void FUN_14101f9a0(void)
{
    FUN_14101df70();
    return;
}
}   // namespace f4m_14101f9a0

// @f4 0x14101f9b0
namespace f4m_14101f9b0 {
struct SearchPolicy;
extern uint32_t DAT_145a5ce58;
extern uint32_t DAT_145a5ce5c;

void FUN_141b10470(uint32_t* type, const char* name, uint32_t seed, bool ignoreCase);

SearchPolicy* FUN_14101f9b0(void* search, uint32_t requestedType)
{
    const uint32_t flags = DAT_145a5ce5c;
    uint32_t policyType;
    if (!(static_cast<uint8_t>(flags) & 1))
    {
        uint32_t nameHash = 0;
        DAT_145a5ce5c = flags | 1;
        FUN_141b10470(&nameHash, "CombatPathingSearchPolicyStandard", 0, false);
        policyType = nameHash;
        DAT_145a5ce58 = policyType;
    }
    else
    {
        policyType = DAT_145a5ce58;
    }

    if (policyType == requestedType && search)
        return reinterpret_cast<SearchPolicy*>(static_cast<unsigned char*>(search) + 0x1e0);
    return 0;
}
}   // namespace f4m_14101f9b0

// @f4 0x14101fa30
namespace f4m_14101fa30 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// the path request's data ahead of its search policy base.  src: reasoned
struct CombatPathRequestData_14101fa30 {
    char data[0x1e0];
};

// the search policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingSearchPolicy_14101fa30 {
    uint32_t unk00;
};

struct CombatPathRequest_14101fa30 : CombatPathRequestData_14101fa30, CombatPathingSearchPolicy_14101fa30 {
};

// src: reasoned name (returns the "CombatPathingSearchPolicyStandard" base when asked for that type id)
CombatPathingSearchPolicy_14101fa30* GetSearchPolicy_14101fa30(CombatPathRequest_14101fa30* request, uint32_t typeID)
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = hash;
    }
    CombatPathingSearchPolicy_14101fa30* policy = 0;
    if (DAT_145a5ce58 == typeID) policy = request;
    return policy;
}
}   // namespace f4m_14101fa30

// @f4 0x14101fac0
namespace f4m_14101fac0 {
void FUN_14101e2d0();

void FUN_14101fac0(void)
{
    FUN_14101e2d0();
    return;
}
}   // namespace f4m_14101fac0

// @f4 0x14101fad0
namespace f4m_14101fad0 {
// Nothing in the executable names this function or the object it reads: no name covers the address and
// nothing anywhere refers to either, so both keep a placeholder built from the address.  The structure
// below is the read and nothing more - the code touches one dword at +0xa8 and writes nothing at all, so
// everything before that offset stays one opaque block rather than fields invented to fill it.
struct Holder_14101fad0
{
    unsigned char gap_00[0xa8];                 // +0x00: never looked at here
    unsigned int field_a8;                      // +0xa8: the only storage this function reaches
};

// Asks whether the stored value sits inside the closed range 2 through 5.  The value is read once and the
// question is then asked of it twice, at both ends; that single read is what the code does rather than two
// reads of the member, and it is why the value is held here.  The answer occupies one byte and every way
// through the function answers it the same way, so the whole job is the comparison.
//
// The bounds are left as the two ends of the range on purpose: the code reaches one subtraction and one
// unsigned comparison, which is where a compiler folds a two-ended question, and writing the subtraction
// out by hand instead - even at the same length - lands the load in a different register and subtracts the
// other way round.  Which side of the range the value comes from is not part of the question: read as a
// signed number the same two ends fold the same way, so nothing here says how the field was declared.
bool FUN_14101fad0(const Holder_14101fad0 *self)
{
    unsigned int value = self->field_a8;

    return value >= 2 && value <= 5;
}
}   // namespace f4m_14101fad0

// @f4 0x14101fae0
namespace f4m_14101fae0 {
struct Record_14101fae0
{
    unsigned __int64 field00, field08, field10, field18, field20, field28;
    float value;
};

// src: reasoned - checks whether the record's float value is negative.
bool IsRecordValueNegative(const Record_14101fae0* record)
{
    return 0.0f > record->value;
}
}   // namespace f4m_14101fae0

// @f4 0x14101faf0
namespace f4m_14101faf0 {
// FUN_14101faf0: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 88-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_14101faf0 {
    void FUN_14101faf0(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_14101faf0::FUN_14101faf0(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 88);
}
}   // namespace f4m_14101faf0

// @f4 0x14101fb30
namespace f4m_14101fb30 {
// FUN_14101fb30: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_14101fb30 {
    void FUN_14101fb30(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_14101fb30::FUN_14101fb30(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 8);
}
}   // namespace f4m_14101fb30

// @f4 0x14101fb70
namespace f4m_14101fb70 {
// FUN_14101fb70: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 24-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_14101fb70 {
    void FUN_14101fb70(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_14101fb70::FUN_14101fb70(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 24);
}
}   // namespace f4m_14101fb70

// @f4 0x14101fdf0
namespace f4m_14101fdf0 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
};

class CombatNavmeshSearch;
class CombatPathingRequest;

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: find cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindCover
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        spCoverSearch = static_cast<CombatCoverSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatCoverSearch> spCoverSearch;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

template <class Goal, class Search>
class CombatPathingRequestGeneric;

// A smart pointer to an intrusively counted object.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class Unknown14101fdf0SmartPointer {
public:
    T* pObject;
};

// The path request wrapper of a pathing request type.  src: PC_PDB_2019 CombatPathRequest
template <class Request>
class CombatPathRequest {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown14101fdf0SmartPointer<CombatPathingRequest> spRequest;
};

// A path request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathRequestGeneric
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> > {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Goal GoalData;
    Search SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x14101fdf0
template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> >::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_14101fdf0
