// src/f4staging/f4blk_140870000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x14087e000
namespace f4m_14087e000 {
// Does nothing (an empty override or callback).
void FUN_14087e000()
{
}
}   // namespace f4m_14087e000

// @f4 0x14087e010
namespace f4m_14087e010 {
// Does nothing (an empty override or callback).
void FUN_14087e010()
{
}
}   // namespace f4m_14087e010

// @f4 0x14087e020
namespace f4m_14087e020 {
// Does nothing (an empty override or callback).
void FUN_14087e020()
{
}
}   // namespace f4m_14087e020

// @f4 0x14087e030
namespace f4m_14087e030 {
// Does nothing (an empty override or callback).
void FUN_14087e030()
{
}
}   // namespace f4m_14087e030

// @f4 0x14087e040
namespace f4m_14087e040 {
// Does nothing (an empty override or callback).
void FUN_14087e040()
{
}
}   // namespace f4m_14087e040

// @f4 0x14087e050
namespace f4m_14087e050 {
// Sets up a combat navmesh search for a charge request: after the base request's setup succeeds, the request's goal
// and search policy data are copied into the search's own policies (each one only when the search has it).
// Names from the PDB (src: PDB 1.10.155): CombatPathingRequestGeneric with SetupSearch, GoalData and SearchData,
// CombatPathingRequest::SetupSearch, CombatNavmeshSearch's GetGoalPolicy and GetSearchPolicy, the two policies'
// assignment operators (the callees in comments; they keep their placeholders); class names also from RTTI. The
// types are private stand-ins until include/ has them, with offset names for the ranges this function does not touch.

// src: PDB 1.10.155 (size)
class CombatPathingGoalPolicyCharge
{
public:
    CombatPathingGoalPolicyCharge& FUN_140864180(const CombatPathingGoalPolicyCharge& other);   // operator=

    uint8_t unknown000[0x38];
};

// src: PDB 1.10.155 (size)
class CombatPathingSearchPolicyCharge
{
public:
    void FUN_140853410(const CombatPathingSearchPolicyCharge& other);   // operator=

    uint8_t unknown000[0x58];
};

// src: RTTI
class CombatNavmeshSearch
{
public:
    CombatPathingGoalPolicyCharge* FUN_1408597b0();     // GetGoalPolicy<CombatPathingGoalPolicyCharge>
    CombatPathingSearchPolicyCharge* FUN_14085a180();   // GetSearchPolicy<CombatPathingSearchPolicyCharge>
};

// src: RTTI
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    bool FUN_1411eda30(CombatNavmeshSearch* search);   // CombatPathingRequest::SetupSearch

    uint8_t unknown008[0x160];
};

// src: PDB 1.10.155 (class template, members and function)
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    virtual bool SetupSearch(CombatNavmeshSearch* search);

    GoalPolicy   GoalData;     // 168
    SearchPolicy SearchData;   // 1A0
};

template <>
bool CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::SetupSearch(
    CombatNavmeshSearch* search)
{
    bool result = CombatPathingRequest::FUN_1411eda30(search);
    if (result)
    {
        CombatPathingGoalPolicyCharge* goalPolicy = search->FUN_1408597b0();
        if (goalPolicy)
            goalPolicy->FUN_140864180(GoalData);
        CombatPathingSearchPolicyCharge* searchPolicy = search->FUN_14085a180();
        if (searchPolicy)
            searchPolicy->FUN_140853410(SearchData);
    }
    return result;
}
}   // namespace f4m_14087e050

// @f4 0x14087e0c0
namespace f4m_14087e0c0 {
struct Vec3_14087e0c0 {
    uint32_t x, y, z;
};

struct Quad_14087e0c0 {
    uint32_t e, f, g, h;
};

class CombatPathingGoalPolicyWithdraw {
public:
    uint64_t a;
    Vec3_14087e0c0 pos;
    Quad_14087e0c0 quad;
    uint32_t pad;
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint64_t a, b, c;
    uint32_t d;
};

class CombatNavmeshSearch {
public:
    template <class T> T* GetGoalPolicy();
    template <class T> T* GetSearchPolicy();
};

class CombatPathingRequest {
public:
    bool FUN_1411eda30(CombatNavmeshSearch* apSearch);
    char pad[0x168];
};

class CombatPathingRequestGeneric_14087e0c0 : public CombatPathingRequest {
public:
    bool FUN_14087e0c0(CombatNavmeshSearch* apSearch);

    CombatPathingGoalPolicyWithdraw GoalData;       // 0x168
    CombatPathingSearchPolicyWithdraw SearchData;   // 0x190
};

bool CombatPathingRequestGeneric_14087e0c0::FUN_14087e0c0(CombatNavmeshSearch* apSearch)
{
    bool result = FUN_1411eda30(apSearch);
    if (result)
    {
        CombatPathingGoalPolicyWithdraw* goal = apSearch->GetGoalPolicy<CombatPathingGoalPolicyWithdraw>();
        if (goal)
        {
            goal->a = GoalData.a;
            goal->pos = GoalData.pos;
            goal->quad = GoalData.quad;
        }
        CombatPathingSearchPolicyWithdraw* search = apSearch->GetSearchPolicy<CombatPathingSearchPolicyWithdraw>();
        if (search)
        {
            search->a = SearchData.a;
            search->b = SearchData.b;
            search->c = SearchData.c;
            search->d = SearchData.d;
        }
    }
    return result;
}
}   // namespace f4m_14087e0c0

// @f4 0x14087e190
namespace f4m_14087e190 {
// Opens a gap at index first in two parallel arrays by shifting [first, last) up one slot.

void FUN_14087e190(void* owner, unsigned int first, unsigned int last)
{
    struct SlotEntry
    {
        unsigned long long key;
        unsigned long long value;
    };
    struct SlotTable_14087e190
    {
        SlotEntry entries[84];
        unsigned long long header;
        void* refs[84];
    };

    SlotTable_14087e190* table = static_cast<SlotTable_14087e190*>(owner);
    unsigned int count = last - first;
    if (count != 0) {
        memmove_s(table->entries + first + 1, count * sizeof(SlotEntry), table->entries + first, count * sizeof(SlotEntry));
        memmove_s(table->refs + first + 1, count * sizeof(void*), table->refs + first, count * sizeof(void*));
    }
}
}   // namespace f4m_14087e190

// @f4 0x14087e3e0
namespace f4m_14087e3e0 {
struct ProcessOptions
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknowna0;
    uintptr_t unknowna8;
    uintptr_t unknownb0;
    uintptr_t unknownb8;
    uintptr_t unknownc0;
    uintptr_t unknownc8;
    uintptr_t unknownd0;
    uintptr_t unknownd8;
    uintptr_t unknowne0;
    uintptr_t unknowne8;
    uintptr_t unknownf0;
    uintptr_t unknownf8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    uintptr_t unknown120;
    uintptr_t unknown128;
    uintptr_t unknown130;
    uintptr_t unknown138;
    uint32_t unknown140;
    uint32_t flags;

    bool AllowsModeTwo() const
    {
        const uint8_t lowFlags = *reinterpret_cast<const uint8_t*>(&flags);
        return (static_cast<uint8_t>(flags >> 1) & 1) && (lowFlags & 1);
    }
};

struct ProcessController
{
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void Unknown7();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual ProcessOptions* GetOptions();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Prepare();
    uintptr_t unknown08;
    uint32_t unknown10;
    uint32_t type;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknowna0;
    uintptr_t unknowna8;
    uintptr_t unknownb0;
    uint32_t state;

    void FUN_14087e3e0();
};

void FUN_1411dc520(ProcessController* controller, uint32_t mode);
void FUN_1408ab660(ProcessController* controller);
void FUN_14086a9b0(ProcessController* controller);

void ProcessController::FUN_14087e3e0()
{
    if (state == 0)
    {
        if (type - 5 > 1)
            Prepare();

        FUN_1411dc520(this, type == 2 && GetOptions()->AllowsModeTwo() ? 2 : 1);
        state = 7;
    }
    else if (state == 2)
        FUN_1408ab660(this);
    else
        FUN_14086a9b0(this);
}
}   // namespace f4m_14087e3e0

// @f4 0x14087e470
namespace f4m_14087e470 {
// addr: 0x14087e470
// src: reasoned, name from PC_PDB_2019 0x14087e470
// CombatSharedPathT<CombatPath>::Start

extern "C" void FUN_1411dc520(void* pPath, int eState);
extern "C" void FUN_1411d91a0(void* pPath);
extern "C" void FUN_14086ac60(void* pPath);

struct PathingRequest_14087e470 {
    uint8_t m_pad000[0x144];
    uint32_t uiFlags;
};

struct CombatPath_14087e470 {
    virtual void V00() = 0;
    virtual void V01() = 0;
    virtual void V02() = 0;
    virtual void V03() = 0;
    virtual void V04() = 0;
    virtual void V05() = 0;
    virtual void V06() = 0;
    virtual void V07() = 0;
    virtual void V08() = 0;
    virtual void V09() = 0;
    virtual void V10() = 0;
    virtual void V11() = 0;
    virtual void V12() = 0;
    virtual void V13() = 0;
    virtual void V14() = 0;
    virtual void V15() = 0;
    virtual void V16() = 0;
    virtual PathingRequest_14087e470* GetPathingRequest() = 0;
    virtual void V18() = 0;
    virtual void V19() = 0;
    virtual void V20() = 0;
    virtual void V21() = 0;
    virtual void V22() = 0;
    virtual void V23() = 0;
    virtual void V24() = 0;
    virtual void V25() = 0;
    virtual void Reset() = 0;

    uint8_t m_pad008[0x0C];
    int32_t eState;
    uint8_t m_pad018[0x68];
    int32_t eInternalState;
    int32_t InternalFlags;
};

void FUN_14087e470(CombatPath_14087e470* self)
{
    int32_t eInternal = self->eInternalState;
    if (eInternal == 0) {
        if ((uint32_t)(self->eState - 5) > 1) {
            self->Reset();
        }
        PathingRequest_14087e470* pRequest;
        if (self->eState == 2 && (pRequest = self->GetPathingRequest(), (bool)((pRequest->uiFlags >> 1) & 1)) && (bool)(pRequest->uiFlags & 1)) {
            FUN_1411dc520(self, 2);
        } else {
            FUN_1411dc520(self, 1);
        }
        self->eInternalState = 7;
    } else if (eInternal == 2) {
        FUN_1411d91a0(self);
    } else {
        FUN_14086ac60(self);
    }
}
}   // namespace f4m_14087e470

// @f4 0x14087e9e0
namespace f4m_14087e9e0 {
// src: reasoned name

void* FUN_14087e220(void*, void*);

void* FUN_14087e9e0(char* rcx)
{
    return FUN_14087e220(rcx + 272, rcx);
}
}   // namespace f4m_14087e9e0

// @f4 0x14087e9f0
namespace f4m_14087e9f0 {
// src: reasoned name

void* FUN_14087e300(void*, void*);

void* FUN_14087e9f0(char* rcx)
{
    return FUN_14087e300(rcx + 208, rcx);
}
}   // namespace f4m_14087e9f0

// @f4 0x14087ea00
namespace f4m_14087ea00 {
// src: reasoned name

void* FUN_14087e220(void*, void*);

void* FUN_14087ea00(char* rcx)
{
    return FUN_14087e220(rcx + 216, rcx);
}
}   // namespace f4m_14087ea00

// @f4 0x14087ea10
namespace f4m_14087ea10 {
// src: reasoned name

void* FUN_14087e300(void*, void*);

void* FUN_14087ea10(char* rcx)
{
    return FUN_14087e300(rcx + 152, rcx);
}
}   // namespace f4m_14087ea10

// @f4 0x14087ea20
namespace f4m_14087ea20 {
// src: reasoned name

void* FUN_14087e220(void*, void*);

void* FUN_14087ea20(char* rcx)
{
    return FUN_14087e220(rcx + 184, rcx);
}
}   // namespace f4m_14087ea20

// @f4 0x14087ea30
namespace f4m_14087ea30 {
// src: reasoned name

void* FUN_14087e300(void*, void*);

void* FUN_14087ea30(char* rcx)
{
    return FUN_14087e300(rcx + 120, rcx);
}
}   // namespace f4m_14087ea30

// @f4 0x14087ea40
namespace f4m_14087ea40 {
void FUN_14087e220(void* apA, void* apB);

void FUN_14087ea40(char* apThis)
{
	FUN_14087e220(apThis + 0x80, apThis);
}
}   // namespace f4m_14087ea40

// @f4 0x14087ea50
namespace f4m_14087ea50 {
// src: reasoned name

void* FUN_14087e300(void*, void*);

void* FUN_14087ea50(char* rcx)
{
    return FUN_14087e300(rcx + 64, rcx);
}
}   // namespace f4m_14087ea50

// @f4 0x14087ea60
namespace f4m_14087ea60 {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    OrCheckChecker* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool FUN_14087ea60(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace f4m_14087ea60

// @f4 0x14087eab0
namespace f4m_14087eab0 {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    OrCheckChecker* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool FUN_14087eab0(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace f4m_14087eab0

// @f4 0x14087eb00
namespace f4m_14087eb00 {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    OrCheckChecker* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool FUN_14087eb00(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace f4m_14087eb00

// @f4 0x14087eb50
namespace f4m_14087eb50 {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    OrCheckChecker* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool FUN_14087eb50(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace f4m_14087eb50

// @f4 0x14087ebc0
namespace f4m_14087ebc0 {
// src: reasoned name. One 0x28-byte item of the array.
struct SwappedItem28 {
    char unk[0x28];
};

// src: reasoned name. The array's block of 0x28-byte items.
struct SwappedItemArray {
    SwappedItem28* items;  // 00
};

void FUN_141b11260(void* first, void* second, void* scratch, uint32_t size);  // swaps two blocks of the size

// src: reasoned name (one instance of a swap template). Swaps the items at the two indices through a scratch item.
void FUN_14087ebc0(SwappedItemArray* array, uint32_t first, uint32_t second)
{
    SwappedItem28 scratch;
    FUN_141b11260(&array->items[first], &array->items[second], &scratch, sizeof(SwappedItem28));
}
}   // namespace f4m_14087ebc0

// @f4 0x14087ec00
namespace f4m_14087ec00 {
void FUN_141b11260(void* first, void* second, void* temporary, uint32_t itemSize);  // swaps two items through the temporary

// src: reasoned name (one instance of a BSTArray template). Swaps two 0x28-byte items, using a temporary on the
// stack.
void FUN_14087ec00(void* first, void* second)
{
    char temporary[0x28];
    FUN_141b11260(first, second, temporary, 0x28);
}
}   // namespace f4m_14087ec00

// @f4 0x14087ec70
namespace f4m_14087ec70 {
// A pair of spin locks to swap.  src: PC_PDB_2019
class CombatAutoSwapSpinlocks
{
public:
    BSSpinLock* pSpinLock1;   // 0x00
    BSSpinLock* pSpinLock2;   // 0x08

    void Unlock();
};

// src: PC_PDB_2019 0x14087ec70
void CombatAutoSwapSpinlocks::Unlock()
{
    if (pSpinLock1 != NULL && pSpinLock2 != NULL)
    {
        pSpinLock2->Unlock();
        pSpinLock1->Lock();
        pSpinLock1 = NULL;
        pSpinLock2 = NULL;
    }
}
}   // namespace f4m_14087ec70

// @f4 0x14087eef0
namespace f4m_14087eef0 {
#pragma warning(disable:4800)

// src: PC_PDB_2019 0x14087eef0
// CombatBehaviorDynamicSelector<ConditionalChildSelector>::Update

class CombatBehaviorTreeNode;
class CombatBehaviorThread;

class CombatBehavior {
protected:
    void StartChildThread(CombatBehaviorThread* thread, unsigned int childIndex, bool force) const;
};

class CombatBehaviorNode : public CombatBehavior {
};

class ConditionalChildSelector {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode* node, unsigned int index) const;
};

class CombatBehaviorThread {
public:
    void Ascend();
    void Abort();
    void SetFailed(bool failed);

    char reserved0[0x138];
    CombatBehaviorTreeNode* pActiveChild;
    char reserved1[8];
    unsigned int uiStatus;
    char reserved2[4];
    unsigned int uiFlags;
};

struct AITimer {
    float fTime;
    float fInterval;

    void Set(float time, float interval) { fTime = time; fInterval = interval; }
};

extern float DAT_145ac7a08;
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

template <class Selector>
class CombatBehaviorDynamicSelector : public CombatBehaviorNode, public Selector {
public:
    CombatBehaviorThread* pChildThread;
    unsigned int uiCurrentChild;
    float fInterval;
    AITimer UpdateTimer;

    void Update();
};

// src: PC_PDB_2019 0x14087eef0
void CombatBehaviorDynamicSelector<ConditionalChildSelector>::Update()
{
    CombatBehaviorThread* current = DAT_146a8c8f0;
    if (pChildThread->pActiveChild == 0) {
        unsigned int status = pChildThread->uiStatus;
        if (status == 2) {
            if (uiCurrentChild != (unsigned int)-1) {
                StartChildThread(pChildThread, uiCurrentChild, true);
                UpdateTimer.Set(DAT_145ac7a08, fInterval);
            } else {
                current->SetFailed(true);
                current->Ascend();
            }
            return;
        }
        if (status == 1) {
            current->SetFailed(static_cast<bool>(status));
        }
        DAT_146a8c8f0->Ascend();
        return;
    }

    if (DAT_145ac7a08 - UpdateTimer.fTime >= UpdateTimer.fInterval) {
        if (pChildThread->uiStatus == 2) {
            return;
        }
        unsigned int selected = ConditionalChildSelector::SelectChild(current->pActiveChild, (unsigned int)-1);
        if (selected != uiCurrentChild) {
            uiCurrentChild = selected;
            pChildThread->Abort();
            DAT_146a8c8f0->uiFlags |= 1u;
        } else {
            UpdateTimer.Set(DAT_145ac7a08, fInterval);
        }
    }
}
}   // namespace f4m_14087eef0
