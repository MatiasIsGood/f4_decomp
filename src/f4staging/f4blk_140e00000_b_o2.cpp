// src/f4staging/f4blk_140e00000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x140e0b050
namespace f4m_140e0b050 {
class TESForm;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->refCount) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

struct EquippedItemState {
    uint8_t pad00[0x38];
    int iAttackState;
};

struct EquippedItem {
    TESForm* pObject;
    uint8_t pad08[0x18];
    EquippedItemState* pState;
};

struct EquippedItemArray;

class AIProcess {
public:
    BSSpinLock* GetEquippedItemLock();
    EquippedItemArray* GetEquippedItemArray();
};

BSSpinLock* FUN_140e7ace0(AIProcess* apProcess);
EquippedItemArray* FUN_140e7ad00(AIProcess* apProcess);

struct AttackFunctor {
    uint8_t pad[8];
};

struct AttackStateLambda {
    bool* pbFound;
    const AttackFunctor* pFunctor;
};

struct EquippedItemFilter {
    const uint8_t* pFormType;
    const AttackStateLambda* const* ppLambda;
};

class Actor {
public:
    uint8_t pad000[0x130];
    uint32_t uiActorStateFlags;
    uint8_t pad134[0x300 - 0x134];
    AIProcess* pCurrentProcess;
};

BSContainer::ForEachResult FUN_140e0a740(EquippedItemArray* apArray, const EquippedItemFilter* apFilter);

BSContainer::ForEachResult FUN_140e0b050(const Actor* self, const AttackFunctor& arFunctor)
{
    bool bfoundMeleeAttackState = false;
    AttackStateLambda lambda = { &bfoundMeleeAttackState, &arFunctor };
    uint8_t uiFormType = 0x2b;
    const AttackStateLambda* pLambda = &lambda;
    AIProcess* pProcess = self->pCurrentProcess;
    BSSpinLock* pLock = FUN_140e7ace0(pProcess);
    if (pLock)
        pLock->Lock();
    EquippedItemArray* pArray = FUN_140e7ad00(pProcess);
    BSContainer::ForEachResult result;
    if (pArray) {
        EquippedItemFilter filter = { &uiFormType, &pLambda };
        result = FUN_140e0a740(pArray, &filter);
    } else {
        result = BSContainer::kContinue;
    }
    if (pLock)
        pLock->Unlock();
    if (result == BSContainer::kContinue && !bfoundMeleeAttackState && (self->uiActorStateFlags & 0xe000000)) {
        BGSObjectInstance instance(0, 0);
        unsigned int uiState = (self->uiActorStateFlags >> 25) & 7;
        bool bMatch = false;
        if (uiState - 8 <= 4)
            bMatch = true;
        else if (uiState - 0xf <= 1)
            bMatch = true;
        return bMatch ? BSContainer::kStop : BSContainer::kContinue;
    }
    return result;
}
}   // namespace f4m_140e0b050

// @f4 0x140e0b190
namespace f4m_140e0b190 {
// src: PC_PDB_2019 0x140e0b190 (declaration types; members are read and written at byte offsets)

uint64_t FUN_140e0ba90(uint64_t, uint8_t, uint8_t*);

class TESForm;
class TBO_InstanceData;

struct RefCounted140e0b190
{
    virtual void DeleteThis(uint32_t a_flags);
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis(1);
        }
    }
    long refCount;
};

struct InstancePtr140e0b190
{
    RefCounted140e0b190* ptr;
    ~InstancePtr140e0b190()
    {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

// src: PC_PDB_2019 0x1402f7b50
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* a_object, TBO_InstanceData* a_instanceData);

    TESForm* object;
    InstancePtr140e0b190 instanceData;
};

uint32_t FUN_140e0b190(uint8_t* a0, uint64_t a1)
{
    uint64_t l28[2];
    uint8_t h8;
    uint64_t h10;
    uint64_t t0;
    uint32_t result;
    t0 = *(uint64_t*)(a0 + 0x300);
    *(uint64_t*)((uint8_t*)l28) = (uint64_t)(uint8_t*)&h8;
    *(uint64_t*)((uint8_t*)l28 + 0x8) = a1;
    h10 = (uint64_t)((uint8_t*)l28);
    h8 = (uint8_t)0x0;
    result = (uint32_t)FUN_140e0ba90(t0, (uint8_t)0x2b, (uint8_t*)&h10);
    if (result == 1 && h8 == 0 && (*(uint32_t*)(a0 + 0x130) & 0xe000000) != 0) {
        BGSObjectInstance inst(0, 0);
        result = 0;
    }
    return result;
}
}   // namespace f4m_140e0b190

// @f4 0x140e0b220
namespace f4m_140e0b220 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* FUN_14008a430(Owner* owner);
void* FUN_140098fd0(Owner* owner);
void FUN_140e0a370(void* target, Output* output);
void FUN_140e07cc0(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void FUN_140e0b220(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = FUN_14008a430(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                FUN_140e0a370(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = FUN_140098fd0(owner);
        }
        FUN_140e07cc0(output, value);
    }
}
}   // namespace f4m_140e0b220

// @f4 0x140e0b2d0
namespace f4m_140e0b2d0 {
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
uint32_t FUN_140e0a240(void* object, PointerPair* pair);

uint32_t FUN_140e0b2d0(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140e0a240(target, &pair);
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
}   // namespace f4m_140e0b2d0

// @f4 0x140e0b380
namespace f4m_140e0b380 {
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
uint32_t FUN_140e0a080(void* object, PointerPair* pair);

uint32_t FUN_140e0b380(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140e0a080(target, &pair);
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
}   // namespace f4m_140e0b380

// @f4 0x140e0b530
namespace f4m_140e0b530 {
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
uint32_t FUN_140e0a590(void* object, PointerPair* pair);

uint32_t FUN_140e0b530(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140e0a590(target, &pair);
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
}   // namespace f4m_140e0b530

// @f4 0x140e0b5e0
namespace f4m_140e0b5e0 {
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
uint32_t FUN_140e0a160(void* object, PointerPair* pair);

uint32_t FUN_140e0b5e0(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140e0a160(target, &pair);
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
}   // namespace f4m_140e0b5e0

// @f4 0x140e0b720
namespace f4m_140e0b720 {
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
uint32_t FUN_140e09fd0(void* object, PointerPair* pair);

uint32_t FUN_140e0b720(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140e09fd0(target, &pair);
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
}   // namespace f4m_140e0b720

// @f4 0x140e0b7d0
namespace f4m_140e0b7d0 {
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
uint32_t FUN_140e0a8d0(void* object, PointerPair* pair);

uint32_t FUN_140e0b7d0(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140e0a8d0(target, &pair);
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
}   // namespace f4m_140e0b7d0

// @f4 0x140e0b880
namespace f4m_140e0b880 {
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
uint32_t FUN_140e09f20(void* object, PointerPair* pair);

uint32_t FUN_140e0b880(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140e09f20(target, &pair);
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
}   // namespace f4m_140e0b880

// @f4 0x140e0b930
namespace f4m_140e0b930 {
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
uint32_t FUN_140e0a740(void* object, PointerPair* pair);

uint32_t FUN_140e0b930(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140e0a740(target, &pair);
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
}   // namespace f4m_140e0b930

// @f4 0x140e0b9e0
namespace f4m_140e0b9e0 {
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
uint32_t FUN_140e0a480(void* object, PointerPair* pair);

uint32_t FUN_140e0b9e0(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140e0a480(target, &pair);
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
}   // namespace f4m_140e0b9e0

// @f4 0x140e0bb80
namespace f4m_140e0bb80 {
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
uint32_t FUN_140e0a810(void* object, PointerPair* pair);

uint32_t FUN_140e0bb80(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140e0a810(target, &pair);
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
}   // namespace f4m_140e0bb80

// @f4 0x140e0bcf0
namespace f4m_140e0bcf0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e0bcf0 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140e0a740(void*, void**);

int FUN_140e0bcf0(Rel140e0bcf0* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e0bcf0* obj = (Rel140e0bcf0*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140e0a740(t, pr);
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
}   // namespace f4m_140e0bcf0

// @f4 0x140e0bd90
namespace f4m_140e0bd90 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140e0ba90(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140e0bd90(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140e0ba90(process, 0x2b, &slot);
}
}   // namespace f4m_140e0bd90

// @f4 0x140e0bdb0
namespace f4m_140e0bdb0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e0bdb0 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140e0a590(void*, void**);

int FUN_140e0bdb0(Rel140e0bdb0* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e0bdb0* obj = (Rel140e0bdb0*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140e0a590(t, pr);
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
}   // namespace f4m_140e0bdb0

// @f4 0x140e0be50
namespace f4m_140e0be50 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e0be50 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140e0a810(void*, void**);

int FUN_140e0be50(Rel140e0be50* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e0be50* obj = (Rel140e0be50*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140e0a810(t, pr);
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
}   // namespace f4m_140e0be50

// @f4 0x140e0bef0
namespace f4m_140e0bef0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e0bef0 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140e09fd0(void*, void**);

int FUN_140e0bef0(Rel140e0bef0* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e0bef0* obj = (Rel140e0bef0*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140e09fd0(t, pr);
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
}   // namespace f4m_140e0bef0

// @f4 0x140e0bf90
namespace f4m_140e0bf90 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e0bf90 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140e09f20(void*, void**);

int FUN_140e0bf90(Rel140e0bf90* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e0bf90* obj = (Rel140e0bf90*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140e09f20(t, pr);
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
}   // namespace f4m_140e0bf90
