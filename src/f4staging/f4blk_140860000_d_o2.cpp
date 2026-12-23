// src/f4staging/f4blk_140860000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include <intrin.h>

// @f4 0x14086d080
namespace f4m_14086d080 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_14085f240(void* object);

void FUN_14086d080()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* object = DAT_1438cc980.Allocate(0x1a8, 0, false);
    if (object != NULL)
        FUN_14085f240(object);
}
}   // namespace f4m_14086d080

// @f4 0x14086d0d0
namespace f4m_14086d0d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* state);
void* FUN_14085f450(void* memory);

void* FUN_14086d0d0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = DAT_1438cc980.Allocate(0x140, 0, false);
    if (memory != NULL)
        return FUN_14085f450(memory);
    return NULL;
}
}   // namespace f4m_14086d0d0

// @f4 0x14086d120
namespace f4m_14086d120 {
extern "C" {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
}

void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_14085f5c0(void* object);

void FUN_14086d120()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* object = DAT_1438cc980.Allocate(0x170, 0, false);
    if (object != NULL)
        FUN_14085f5c0(object);
}
}   // namespace f4m_14086d120

// @f4 0x14086d170
namespace f4m_14086d170 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_14085f7d0(void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_14086d170()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 264, 0, 0);
    if (result != 0) {
        FUN_14085f7d0(result);
    }
}
}   // namespace f4m_14086d170

// @f4 0x14086d1c0
namespace f4m_14086d1c0 {
void FUN_141b0f450(MemoryManager* pool, int* state);
void* FUN_14085f940(void* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_14086d1c0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = DAT_1438cc980.Allocate(0x150, 0, false);
    if (memory != NULL)
        return FUN_14085f940(memory);
    return NULL;
}
}   // namespace f4m_14086d1c0

// @f4 0x14086d210
namespace f4m_14086d210 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void* FUN_14085fb40(void* object);  // constructs the object in place and returns it

// src: reasoned name (one instance of a heap factory template). Allocates 0xe8 bytes from the engine heap and
// constructs the object there; null when the heap is out of memory.
void* FUN_14086d210()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = DAT_1438cc980.Allocate(0xe8, 0, false);
    if (memory) {
        return FUN_14085fb40(memory);
    }
    return 0;
}
}   // namespace f4m_14086d210

// @f4 0x14086d260
namespace f4m_14086d260 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void* FUN_14085fc90(void* object);  // constructs the object in place and returns it

// src: reasoned name (one instance of a heap factory template). Allocates 0x118 bytes from the engine heap and
// constructs the object there; null when the heap is out of memory.
void* FUN_14086d260()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = DAT_1438cc980.Allocate(0x118, 0, false);
    if (memory) {
        return FUN_14085fc90(memory);
    }
    return 0;
}
}   // namespace f4m_14086d260

// @f4 0x14086d2b0
namespace f4m_14086d2b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void* FUN_14085fe90(void* object);  // constructs the object in place and returns it

// src: reasoned name (one instance of a heap factory template). Allocates 0xb0 bytes from the engine heap and
// constructs the object there; null when the heap is out of memory.
void* FUN_14086d2b0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = DAT_1438cc980.Allocate(0xb0, 0, false);
    if (memory) {
        return FUN_14085fe90(memory);
    }
    return 0;
}
}   // namespace f4m_14086d2b0

// @f4 0x14086d300
namespace f4m_14086d300 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void* FUN_140860030(void* object);  // constructs the object in place and returns it

// src: reasoned name (one instance of a heap factory template). Allocates 0x1f8 bytes from the engine heap and
// constructs the object there; null when the heap is out of memory.
void* FUN_14086d300()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = DAT_1438cc980.Allocate(0x1f8, 0, false);
    if (memory) {
        return FUN_140860030(memory);
    }
    return 0;
}
}   // namespace f4m_14086d300

// @f4 0x14086d350
namespace f4m_14086d350 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_1411ed6e0(void* request);
extern const void* DAT_142d0a668[];

class BSPathingRequest;
class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyWithdraw;

class CombatPathingRequest
{
public:
    const void* const* vtable;  // 000
    uint8_t baseData[0x160];    // 008
};

template <class Goal, class Search>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    CombatPathingRequestGeneric* Init()
    {
        FUN_1411ed6e0(this);
        vtable = DAT_142d0a668;
        unk168 = 0;
        unk190 = 0;
        unk198 = 0;
        unk1A4 = 0;
        unk1A8 = 0;
        unk1A0.Init();
        return this;
    }

    void* unk168;           // 168
    uint8_t unk170[0x20];   // 170
    void* unk190;           // 190
    void* unk198;           // 198
    struct Counts
    {
        uint16_t first;
        uint16_t second;
        void Init()
        {
            first = 0;
            second = 1;
        }
    };
    Counts unk1A0;          // 1A0
    bool unk1A4;            // 1A4
    uint32_t unk1A8;        // 1A8
};

template <class T, class Base>
struct BSTDerivedCreator
{
    virtual ~BSTDerivedCreator();
    virtual T* Create();
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw> WithdrawRequest;

// Allocates a withdraw pathing request from the default heap and constructs it in place.
// src: RTTI (BSTDerivedCreator vtable, slot 1)
template <>
WithdrawRequest* BSTDerivedCreator<WithdrawRequest, BSPathingRequest>::Create()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(WithdrawRequest), 0, false);
    return memory ? static_cast<WithdrawRequest*>(memory)->Init() : 0;
}
}   // namespace f4m_14086d350

// @f4 0x14086d3e0
namespace f4m_14086d3e0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;


extern long DAT_145c08e70;
void FUN_141b0f450(void* manager, int* state);

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;   // 0x08
};

// src: RTTI
class CombatObjectBase : public NiRefObject
{
public:
    virtual ~CombatObjectBase() throw();
};

// src: RTTI (vtable ??_7CombatChargingSearchData@@6B@)
class CombatChargingSearchData : public CombatObjectBase
{
public:
    CombatChargingSearchData() {}
    virtual ~CombatChargingSearchData() throw();

    char pad[0x50];
};

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual Base* FUN_14086d3e0();
};

template <>
CombatObjectBase* BSTDerivedCreator<CombatChargingSearchData, CombatObjectBase>::FUN_14086d3e0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x60, 0, false);
    return memory ? new (memory) CombatChargingSearchData() : 0;
}
}   // namespace f4m_14086d3e0

// @f4 0x14086d460
namespace f4m_14086d460 {
struct AStarNode
{
    void* m0;
    uint8_t pad8[0x20];
    void* m28;
    uint8_t pad30[0x18];
    void* m48;
    void* m50;
    void* m58;
    void* m60;
};

extern "C" AStarNode* FUN_14087aef0(void*);

struct DefaultConstructNodeHelper
{
    void* rHeap;
    AStarNode* FUN_14086d460() const;
};

AStarNode* DefaultConstructNodeHelper::FUN_14086d460() const
{
    AStarNode* pNode = FUN_14087aef0(rHeap);
    AStarNode* pResult = 0;
    if (pNode != 0)
    {
        pNode->m0 = pResult;
        pNode->m28 = pResult;
        pNode->m48 = pResult;
        pNode->m50 = pResult;
        pNode->m58 = pResult;
        pNode->m60 = pResult;
        pResult = pNode;
    }
    return pResult;
}
}   // namespace f4m_14086d460

// @f4 0x14086d4a0
namespace f4m_14086d4a0 {
class CombatPathingGoalPolicyCharge
{
};

class CombatPathingSearchPolicyCharge
{
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int flags;

public:
    void* FUN_14086d4a0(void* arg1);
};

void* FUN_1408570e0(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::FUN_14086d4a0(void* arg1)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return FUN_1408570e0(this, arg1);
    return FUN_1408570e0(this, arg1);
}
}   // namespace f4m_14086d4a0

// @f4 0x14086d4b0
namespace f4m_14086d4b0 {
class CombatPathingGoalPolicyCharge
{
};

class CombatPathingSearchPolicyCharge
{
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int flags;

public:
    void* FUN_14086d4b0(void* arg1);
};

void* FUN_1408571e0(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::FUN_14086d4b0(void* arg1)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return FUN_1408571e0(this, arg1);
    return FUN_1408571e0(this, arg1);
}
}   // namespace f4m_14086d4b0

// @f4 0x14086d4c0
namespace f4m_14086d4c0 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>
extern char DAT_142d0c488;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_14086d4c0
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_14086d4c0
{
    void* vtbl;
    Owner_FUN_14086d4c0* owner;
};

struct Search_FUN_14086d4c0
{
    void* vtbl;
};

void FUN_14085ec00(void* memory, PathBuilder_FUN_14086d4c0* builder, Owner_FUN_14086d4c0** owner);
Search_FUN_14086d4c0* FUN_14085ecf0(void* memory, PathBuilder_FUN_14086d4c0* builder, Owner_FUN_14086d4c0** owner);

Search_FUN_14086d4c0* FUN_14086d4c0(PathBuilder_FUN_14086d4c0* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x218, 0, false);
            if (memory)
                return FUN_14085ecf0(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_14086d4c0* search = (Search_FUN_14086d4c0*)FUN_141b0efd0(&DAT_1438cc980, 0x220, 0, false);
            if (search)
            {
                FUN_14085ec00(search, self, &self->owner);
                search->vtbl = &DAT_142d0c488;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_14086d4c0

// @f4 0x14086d5d0
namespace f4m_14086d5d0 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>
extern char DAT_142d0c368;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_14086d5d0
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_14086d5d0
{
    void* vtbl;
    Owner_FUN_14086d5d0* owner;
};

struct Search_FUN_14086d5d0
{
    void* vtbl;
};

void FUN_14085ea20(void* memory, PathBuilder_FUN_14086d5d0* builder, Owner_FUN_14086d5d0** owner);
Search_FUN_14086d5d0* FUN_14085eb20(void* memory, PathBuilder_FUN_14086d5d0* builder, Owner_FUN_14086d5d0** owner);

Search_FUN_14086d5d0* FUN_14086d5d0(PathBuilder_FUN_14086d5d0* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x260, 0, false);
            if (memory)
                return FUN_14085eb20(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_14086d5d0* search = (Search_FUN_14086d5d0*)FUN_141b0efd0(&DAT_1438cc980, 0x268, 0, false);
            if (search)
            {
                FUN_14085ea20(search, self, &self->owner);
                search->vtbl = &DAT_142d0c368;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_14086d5d0
