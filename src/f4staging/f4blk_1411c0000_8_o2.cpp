// src/f4staging/f4blk_1411c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1411c8020
namespace f4m_1411c8020 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult_140d23300 : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm_140d23300 {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem_140d23300 {
	TESForm_140d23300* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray_140d23300 {
	EquippedItem_140d23300* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9_140d23300 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor;
};

BSSpinLock* __fastcall FUN_140e7ace0(AIProcess_140d23300* thisPtr);
EquippedItemArray_140d23300* __fastcall FUN_140e7ad00(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult_140d23300 __fastcall FUN_1411c4630(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor,
	EquippedItem_140d23300* arItem);

BSContainer::ForEachResult_140d23300 __fastcall FUN_1411c8020(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9_140d23300& arFunctor)
{
	BSSpinLock* pLock = FUN_140e7ace0(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray_140d23300* pItems = FUN_140e7ad00(thisPtr);
	BSContainer::ForEachResult_140d23300 result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem_140d23300* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem_140d23300* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = FUN_1411c4630(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace f4m_1411c8020

// @f4 0x1411c8110
namespace f4m_1411c8110 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* FUN_140e7ace0(void* object);
void* FUN_140e7ad00(void* object);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
uint32_t FUN_1411c7c10(void* object, PointerPair* pair);

uint32_t FUN_1411c8110(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_1411c7c10(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_1411c8110

// @f4 0x1411c82c0
namespace f4m_1411c82c0 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_1411c8020(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_1411c82c0(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_1411c8020(process, 0x2b, &slot);
}
}   // namespace f4m_1411c82c0

// @f4 0x1411c82e0
namespace f4m_1411c82e0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel1411c82e0 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_1411c7c10(void*, void**);

int FUN_1411c82e0(Rel1411c82e0* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel1411c82e0* obj = (Rel1411c82e0*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_1411c7c10(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_1411c82e0

// @f4 0x1411c8380
namespace f4m_1411c8380 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_1411c81c0(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_1411c8380(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_1411c81c0(process, 0x2b, &slot);
}
}   // namespace f4m_1411c8380

// @f4 0x1411c83c0
namespace f4m_1411c83c0 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern const char DAT_142d090b8[];
extern uint32_t DAT_145a59518;
extern uint32_t DAT_145a59514;
extern uint32_t DAT_145a59520;
extern uint32_t DAT_145a5951c;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath1411c83c0 {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId1411c83c0()
{
    if (!(DAT_145a59518 & 1)) {
        DAT_145a59518 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, DAT_142d090b8, 0, 0);
        DAT_145a59514 = hash;
    }
    return DAT_145a59514;
}

__forceinline uint32_t GetOpenBuilderTypeId1411c83c0()
{
    if (!(DAT_145a59520 & 1)) {
        DAT_145a59520 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = hash;
    }
    return DAT_145a5951c;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId_1411c83c0(CombatPath1411c83c0* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId1411c83c0();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId1411c83c0();
    return GetOpenBuilderTypeId1411c83c0();
}
}   // namespace f4m_1411c83c0

// @f4 0x1411c8470
namespace f4m_1411c8470 {
extern unsigned int DAT_145a59520;
extern unsigned int DAT_145a5951c;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen_1411c8470()
{
    if (!(DAT_145a59520 & 1))
    {
        DAT_145a59520 |= 1;
        unsigned int crc;
        FUN_141b10470(&crc, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = crc;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_1411c8470

// @f4 0x1411c8510
namespace f4m_1411c8510 {
class CombatPathingTypeSink
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t DAT_145ada2dc;
extern uint32_t DAT_145ada2d8;
void FUN_141b10470(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyFindFlankCover": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyFindFlankCoverType(CombatPathingTypeSink* sink)
{
    uint32_t typeID;
    if (!(DAT_145ada2dc & 1)) {
        DAT_145ada2dc |= 1;
        typeID = 0;
        FUN_141b10470(&typeID, "CombatPathingGoalPolicyFindFlankCover", nullptr, nullptr);
        DAT_145ada2d8 = typeID;
    }
    sink->WriteTypeID(DAT_145ada2d8);
}
}   // namespace f4m_1411c8510

// @f4 0x1411c87c0
namespace f4m_1411c87c0 {
// Static blackboard member array; the member size sits at offset 0x18.
struct CombatBlackboardMemberArray  // src: PDB 1.10.155
{
    char pad[0x18];
    unsigned int uiMemberSize;
};

// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase> > >::QInstance  // src: PDB 1.10.155
extern CombatBlackboardMemberArray* FUN_1411d50b0();

// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextCover>()  // src: PDB 1.10.155
__int64 FUN_1411c87c0()
{
    CombatBlackboardMemberArray* members = FUN_1411d50b0();
    return ((members->uiMemberSize + 3u) & 0xFFFFFFFCu) + 40u;
}
}   // namespace f4m_1411c87c0

// @f4 0x1411c87e0
namespace f4m_1411c87e0 {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* FUN_1411d50b0();

unsigned int FUN_1411c87e0()
{
	Result0* r0 = FUN_1411d50b0();
	return ((r0->u18 + 3) & 0xfffffffc) + 0x28;
}
}   // namespace f4m_1411c87e0

// @f4 0x1411c8c10
namespace f4m_1411c8c10 {
namespace BSRandom {
    uint32_t UnsignedInt(uint32_t auiMax);
}

namespace BSTArrayInternal {
    void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t auiItemSize);
}

class CombatConnectedCoverLocation {
public:
    void* pCover;
    uint32_t uiIndex;
    uint32_t uiFlags;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        void* heap;
        char local[N];
    };

    void* GetData() { return isLocal ? local : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    void Swap(uint32_t auiFirst, uint32_t auiSecond)
    {
        T temp;
        BSTArrayInternal::SwapElements(&(*this)[auiFirst], &(*this)[auiSecond], &temp, sizeof(T));
    }
};

template <class T, class Allocator>
void Shuffle(BSTArray<T, Allocator>& arArray);

// Shuffles the array in place: from the last element down, each one is swapped with a random element at or below it.
// src: PC_PDB_2019 0x1411c8c10
template <>
void Shuffle<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256> >(BSTArray<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256> >& arArray)
{
    uint32_t uiSize = arArray.GetSize();
    if (uiSize > 1) {
        for (uint32_t i = uiSize - 1; i > 0; --i) {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            arArray.Swap(i, j);
        }
    }
}
}   // namespace f4m_1411c8c10

// @f4 0x1411c8ca0
namespace f4m_1411c8ca0 {
extern char DAT_142d77e50;
extern char DAT_142d77e90;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1411d1c80();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1411c8ca0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1411d1c80();
    owner = object;
    key = id;
    object->vtable = &DAT_142d77e50;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d77e90;
    return object;
}
}   // namespace f4m_1411c8ca0

// @f4 0x1411c8d60
namespace f4m_1411c8d60 {
extern char DAT_142d77dd0;
extern char DAT_142d77e10;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1411d1d10();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1411c8d60(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1411d1d10();
    owner = object;
    key = id;
    object->vtable = &DAT_142d77dd0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d77e10;
    return object;
}
}   // namespace f4m_1411c8d60

// @f4 0x1411c8e20
namespace f4m_1411c8e20 {
extern char DAT_142d77d50;
extern char DAT_142d77d90;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1411d1da0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1411c8e20(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1411d1da0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d77d50;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d77d90;
    return object;
}
}   // namespace f4m_1411c8e20

// @f4 0x1411c8ee0
namespace f4m_1411c8ee0 {
extern char DAT_142d77cd0;
extern char DAT_142d77d10;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1411d1e50();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1411c8ee0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1411d1e50();
    owner = object;
    key = id;
    object->vtable = &DAT_142d77cd0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d77d10;
    return object;
}
}   // namespace f4m_1411c8ee0

// @f4 0x1411c8fa0
namespace f4m_1411c8fa0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d78090;
extern char DAT_142d780d0;
extern unsigned int DAT_145ada2e0;
extern unsigned int DAT_145ada2e4;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1411c8fa0(Registrant* object)
{
    if ((DAT_145ada2e4 & 1) == 0) {
        DAT_145ada2e4 |= 1;
        DAT_145ada2e0 = FUN_14108a550("CombatChangePositionPathController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ada2e0;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d78090;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d780d0;
    return object;
}
}   // namespace f4m_1411c8fa0
