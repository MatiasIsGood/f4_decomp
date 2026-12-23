// src/f4staging/f4blk_141090000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x14109f9e0
namespace f4m_14109f9e0 {
void FUN_14109e810();

void FUN_14109f9e0(void)
{
    FUN_14109e810();
    return;
}
}   // namespace f4m_14109f9e0

// @f4 0x14109f9f0
namespace f4m_14109f9f0 {
void FUN_14109e8a0();

void FUN_14109f9f0(void)
{
    FUN_14109e8a0();
    return;
}
}   // namespace f4m_14109f9f0

// @f4 0x14109fa00
namespace f4m_14109fa00 {
void FUN_14109e930();

void FUN_14109fa00(void)
{
    FUN_14109e930();
    return;
}
}   // namespace f4m_14109fa00

// @f4 0x14109fa10
namespace f4m_14109fa10 {
void FUN_14109e9e0();

void FUN_14109fa10(void)
{
    FUN_14109e9e0();
    return;
}
}   // namespace f4m_14109fa10

// @f4 0x14109fa20
namespace f4m_14109fa20 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_14109fa20(void* a1, int a2)
{
    int& flag = DAT_145a59504;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CombatPathDestinationActor");
        DAT_145a59500 = result;
    }
    if (DAT_145a59500 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace f4m_14109fa20

// @f4 0x14109fa90
namespace f4m_14109fa90 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_14109fa90(void* a1, int a2)
{
    int& flag = DAT_145a59504;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CombatPathDestinationActor");
        DAT_145a59500 = result;
    }
    if (DAT_145a59500 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_14109fa90

// @f4 0x14109fb00
namespace f4m_14109fb00 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_14109fb00(void* a1, int a2)
{
    int& flag = DAT_145a59504;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CombatPathDestinationActor");
        DAT_145a59500 = result;
    }
    if (DAT_145a59500 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_14109fb00

// @f4 0x14109fb70
namespace f4m_14109fb70 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_14109fb70(void* a1, int a2)
{
    int& flag = DAT_145a59504;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CombatPathDestinationActor");
        DAT_145a59500 = result;
    }
    if (DAT_145a59500 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_14109fb70

// @f4 0x14109fbe0
namespace f4m_14109fbe0 {
struct Actor
{
    uint8_t unknown000[0x110];
    uint8_t unknown110;
};

uint32_t FUN_14109e730(Actor* object, uint32_t typeId);

uint8_t* FUN_14109fbe0(Actor* object, uint32_t typeId)
{
    if (FUN_14109e730(object, typeId) == typeId && object != NULL)
        return &object->unknown110;
    return NULL;
}
}   // namespace f4m_14109fbe0

// @f4 0x14109fc20
namespace f4m_14109fc20 {
struct Actor
{
    uint8_t unknown000[0xd8];
    uint8_t unknown0d8;
};

uint32_t FUN_14109e730();

uint8_t* FUN_14109fc20(Actor* object, uint32_t typeId)
{
    if (FUN_14109e730() == typeId && object != NULL)
        return &object->unknown0d8;
    return NULL;
}
}   // namespace f4m_14109fc20

// @f4 0x14109fc60
namespace f4m_14109fc60 {
// src: reasoned name. An object that may be of a given type; its type part starts at +0xb8.
struct TypedObjectb8 {
    char unk00[0xb8];
    char typedPart[1];  // b8
};

uint32_t FUN_14109e730(TypedObjectb8* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* FUN_14109fc60(TypedObjectb8* object, uint32_t typeId)
{
    if (FUN_14109e730(object) == typeId && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace f4m_14109fc60

// @f4 0x14109fca0
namespace f4m_14109fca0 {
struct Actor
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
};

uint32_t FUN_14109e730(Actor* object);

uint8_t* FUN_14109fca0(Actor* object, uint32_t typeId)
{
    if (FUN_14109e730(object) == typeId && object != NULL)
        return &object->unknown080;
    return NULL;
}
}   // namespace f4m_14109fca0

// @f4 0x14109fce0
namespace f4m_14109fce0 {
void FUN_140872020();

void FUN_14109fce0(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_14109fce0

// @f4 0x14109fcf0
namespace f4m_14109fcf0 {
void FUN_1408720a0();

void FUN_14109fcf0(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_14109fcf0

// @f4 0x14109fd00
namespace f4m_14109fd00 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_14109fd00() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_14109fd00

// @f4 0x14109fd40
namespace f4m_14109fd40 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_14109fd40() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_14109fd40

// @f4 0x14109fd90
namespace f4m_14109fd90 {
// FUN_14109fd90: qword getter at far offset 0x110.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_14109fd90(void* self) { return *(long long*)((char*)self + 0x110); }
}   // namespace f4m_14109fd90

// @f4 0x14109fda0
namespace f4m_14109fda0 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* FUN_14109fda0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14109fda0

// @f4 0x14109fdb0
namespace f4m_14109fdb0 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* FUN_14109fdb0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14109fdb0

// @f4 0x14109fdc0
namespace f4m_14109fdc0 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* FUN_14109fdc0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14109fdc0

// @f4 0x14109fdd0
namespace f4m_14109fdd0 {
__int64 FUN_14109fdd0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14109fdd0

// @f4 0x14109fde0
namespace f4m_14109fde0 {
// FUN_14109fde0: qword getter at far offset 0x110.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_14109fde0(void* self) { return *(long long*)((char*)self + 0x110); }
}   // namespace f4m_14109fde0

// @f4 0x14109fdf0
namespace f4m_14109fdf0 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* FUN_14109fdf0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14109fdf0

// @f4 0x14109fe00
namespace f4m_14109fe00 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* FUN_14109fe00(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14109fe00

// @f4 0x14109fe10
namespace f4m_14109fe10 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* FUN_14109fe10(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14109fe10

// @f4 0x14109fe20
namespace f4m_14109fe20 {
void FUN_14109e730();

void FUN_14109fe20(void)
{
    FUN_14109e730();
    return;
}
}   // namespace f4m_14109fe20

// @f4 0x14109fe30
namespace f4m_14109fe30 {
void FUN_14109e730();

void FUN_14109fe30(void)
{
    FUN_14109e730();
    return;
}
}   // namespace f4m_14109fe30

// @f4 0x14109fe40
namespace f4m_14109fe40 {
void FUN_14109e730();

void FUN_14109fe40(void)
{
    FUN_14109e730();
    return;
}
}   // namespace f4m_14109fe40

// @f4 0x14109fe50
namespace f4m_14109fe50 {
void FUN_14109e730();

void FUN_14109fe50(void)
{
    FUN_14109e730();
    return;
}
}   // namespace f4m_14109fe50

// @f4 0x14109fe60
namespace f4m_14109fe60 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x200];
    uint8_t unknown200;
};

extern int DAT_145a5ce5c;
extern int DAT_145a5ce58;

void FUN_141b10470(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* FUN_14109fe60(SearchPolicyObject* object, int searchPolicy)
{
    int flags = DAT_145a5ce5c;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        DAT_145a5ce5c |= 1;
        FUN_141b10470(&policyIndex, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = DAT_145a5ce58;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown200;
    return NULL;
}
}   // namespace f4m_14109fe60

// @f4 0x14109fee0
namespace f4m_14109fee0 {
void FUN_141b10470(uint32_t* id, const char* name, uint64_t unk3, uint64_t unk4); // computes a type id from a name

// The function's static id and its "initialised" flag, written out because a static local cannot be
// bound to these addresses by name.
extern uint32_t DAT_145a5ce58;
extern uint32_t DAT_145a5ce5c;

// The type id of CombatPathingSearchPolicyStandard.  src: STRING "CombatPathingSearchPolicyStandard"
inline uint32_t GetTypeID_14109fee0()
{
    if (!(DAT_145a5ce5c & 1))
    {
        DAT_145a5ce5c |= 1;
        uint32_t id = 0;
        FUN_141b10470(&id, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = id;
    }
    return DAT_145a5ce58;
}

struct Policy_14109fee0
{
    void* FUN_14109fee0(uint32_t typeID);

    uint8_t unk000[0x200];
    uint8_t standard[1]; // 0x200, the standard search policy part
};

// Returns the standard search policy part when asked for that type, otherwise NULL.
void* Policy_14109fee0::FUN_14109fee0(uint32_t typeID)
{
    if (GetTypeID_14109fee0() == typeID && this)
    {
        return standard;
    }
    return NULL;
}
}   // namespace f4m_14109fee0

// @f4 0x14109ff70
namespace f4m_14109ff70 {
void FUN_14109ea90();

void FUN_14109ff70(void)
{
    FUN_14109ea90();
    return;
}
}   // namespace f4m_14109ff70

// @f4 0x14109ff80
namespace f4m_14109ff80 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_14109ff80(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14109ff80

// @f4 0x14109ffa0
namespace f4m_14109ffa0 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_14109ffa0(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14109ffa0

// @f4 0x14109ffc0
namespace f4m_14109ffc0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14109ffc0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14109ffc0

// @f4 0x14109ffd0
namespace f4m_14109ffd0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14109ffd0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14109ffd0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14109ffd0::FUN_14109ffd0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14109ffd0
