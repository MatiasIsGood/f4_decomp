// src/f4staging/f4blk_1412e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1412ea010
namespace f4m_1412ea010 {
class MemoryManager {
public:
    void FUN_141b0f450(unsigned*);
    void Deallocate(void*, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

namespace BSScript {
class Object {
public:
    unsigned FUN_1426ed210();
    void FUN_1426ebfa0();

    ~Object() { FUN_1426ebfa0(); }
    static void operator delete(void* object)
    {
        if (DAT_1438cce00 != 2)
            DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
        DAT_1438cc980.Deallocate(object, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefCountPolicy>
class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && object->FUN_1426ed210() == 0)
            delete object;
    }
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1412ea010
void BSTArray<ObjectPtr, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    ObjectPtr* next = static_cast<ObjectPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~ObjectPtr();
}
}   // namespace f4m_1412ea010

// @f4 0x1412ea0a0
namespace f4m_1412ea0a0 {
struct BSFixedString_1412ea0a0 {
    const char* data;
    bool operator==(const BSFixedString_1412ea0a0& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_1412ea0a0 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142d8e670[];
    void FUN_142b57d10();
    int atexit(void (*fn)());
    BSFixedString_1412ea0a0* FUN_141b41d40(BSFixedString_1412ea0a0* self, const char* s);
    void FUN_140550b00(void* buf, const char* fmt, const char* a, const char* b);
    BSFixedString_1412ea0a0* FUN_141b41e70(BSFixedString_1412ea0a0* self, const char* s);
    BSFixedString_1412ea0a0* FUN_141b41ed0(BSFixedString_1412ea0a0* self, const BSFixedString_1412ea0a0& rhs);
}

struct BSStringT_1412ea0a0 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_1412ea0a0() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct Pair_1412ea0a0 {
    const char** a;
    const char** b;
};

struct CachedErrorMessageImpl_1412ea0a0 {
    void* vtbl;
    Pair_1412ea0a0* pPair;
    BSFixedString_1412ea0a0 cachedMsg;
    void GetErrorMsg(BSFixedString_1412ea0a0* arMessage) const;
};

// Formats and caches the two-part error message string on first query.
// src: PC_PDB_2019 0x1412ea0a0
void CachedErrorMessageImpl_1412ea0a0::GetErrorMsg(BSFixedString_1412ea0a0* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    if (cachedMsg == DAT_1458d4170) {
        Pair_1412ea0a0* s = pPair;
        {
            BSStringT_1412ea0a0 b;
            FUN_140550b00(&b, DAT_142d8e670, *s->a, *s->b);
            const char* c = b.CStr();
            FUN_141b41e70(const_cast<BSFixedString_1412ea0a0*>(&cachedMsg), c);
        }
    }
    FUN_141b41ed0(arMessage, cachedMsg);
}
}   // namespace f4m_1412ea0a0

// @f4 0x1412ea180
namespace f4m_1412ea180 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_1412e9560(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1412ea180(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_1412e9560(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1412ea180

// @f4 0x1412ea200
namespace f4m_1412ea200 {
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1412ea200

// @f4 0x1412ea230
namespace f4m_1412ea230 {
extern void FUN_1412ea010(void* self, uint32_t index, uint32_t count);

void FUN_1412ea230(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    FUN_1412ea010(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_1412ea230

// @f4 0x1412ea370
namespace f4m_1412ea370 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412ea370(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412ea370

// @f4 0x1412ea3c0
namespace f4m_1412ea3c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412ea3c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412ea3c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412ea3c0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1412ea3c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1412ea3c0(void* context, Entry1412ea3c0** item)
{
    EntryManager1412ea3c0* manager = DAT_1458cd0a0;
    Entry1412ea3c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412ea3c0

// @f4 0x1412ea410
namespace f4m_1412ea410 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1412ea410(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1412ea410

// @f4 0x1412ea440
namespace f4m_1412ea440 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1412ea440(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1412ea440

// @f4 0x1412ea470
namespace f4m_1412ea470 {
extern "C"
{
    extern void* DAT_145adcbb0;
    extern void* DAT_1458d3308;
    extern char DAT_14380b510[];
    extern char DAT_14380b514[];
    extern char DAT_14380b518[];
}

class TESHitEvent;
struct TESMagicEffectApplyEvent;
struct BGSRadiationDamageEvent;

template <class T>
struct BSTEventSink
{
    BSTEventSink() {}
    virtual void HandleEvent(T* event) = 0;
};

struct HitRegistrationList;
struct MagicEffectApplyRegistrationList;
struct RadiationDamageRegistrationList;

template <class T>
struct BSTSmartPointer
{
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
};

union SpinLockValue
{
    volatile unsigned long long whole;
    struct
    {
        unsigned int owningThread;
        volatile unsigned int lockCount;
    } fields;
};

#pragma pack(push, 1)
struct EventGroup
{
    SpinLockValue lock;
    char padding0[0xc];
    unsigned long long zeroC;
    unsigned int zero14;
    void* table;
    char padding1[8];
    unsigned long long zero28;

    EventGroup(void* sentinel)
    {
        lock.fields.owningThread = 0;
        lock.fields.lockCount = 0;
        (void)lock.whole;
        zeroC = 0;
        zero14 = 0;
        zero28 = 0;
        table = sentinel;
    }
};
#pragma pack(pop)

struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Policy>
struct BSTSingletonSDM
{
    char buffer[8];
    BSTSingletonSDM()
    {
        void* base = this;
        if (base)
        {
            DAT_145adcbb0 = static_cast<T*>(this);
        }
        else
        {
            DAT_145adcbb0 = 0;
        }
    }
};

namespace GameScript
{

class CombatEventHandler : public BSTSingletonSDM<CombatEventHandler, BSTSingletonSDMOpStaticBuffer>,
                           public BSTEventSink<TESHitEvent>,
                           public BSTEventSink<TESMagicEffectApplyEvent>,
                           public BSTEventSink<BGSRadiationDamageEvent>
{
public:
    CombatEventHandler();
    void HandleEvent(TESHitEvent*) override {}
    void HandleEvent(TESMagicEffectApplyEvent*) override {}
    void HandleEvent(BGSRadiationDamageEvent*) override {}

    BSTSmartPointer<void> pVM;
    EventGroup hit;
    EventGroup magic;
    EventGroup radiation;
};

CombatEventHandler::CombatEventHandler()
    : hit(DAT_14380b510), magic(DAT_14380b514), radiation(DAT_14380b518)
// src: PC_PDB_2019 0x1412ea470
{
    void* oldVm = pVM.ptr;
    void* vm = DAT_1458d3308;
    void* newVm = *reinterpret_cast<void**>(static_cast<char*>(vm) + 0xb0);
    if (newVm != oldVm)
    {
        if (newVm)
        {
            _InterlockedIncrement(reinterpret_cast<long*>(static_cast<char*>(newVm) + 8));
        }
        pVM.ptr = static_cast<void*>(newVm);
        if (oldVm)
        {
            if (_InterlockedDecrement(reinterpret_cast<long*>(static_cast<char*>(oldVm) + 8)) == 0)
            {
                void* vtable = *reinterpret_cast<void**>(oldVm);
                reinterpret_cast<void(__fastcall*)(void*, int)>(*reinterpret_cast<void**>(vtable))(oldVm, 1);
            }
        }
    }
}

}
}   // namespace f4m_1412ea470

// @f4 0x1412ea580
namespace f4m_1412ea580 {
uint64_t FUN_1412fa0c0(uint64_t, uint64_t, uint8_t);
uint64_t FUN_1412f9fa0(uint64_t, uint64_t, uint8_t);
uint64_t FUN_1412f9e80(uint64_t, uint64_t, uint8_t);
class DispatchInterface1412ea580_82 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142d8e880[];
extern unsigned char DAT_1413033f0[];
extern unsigned char DAT_142d8e898[];
extern unsigned char DAT_142d8e8b0[];
extern unsigned char DAT_1413033e0[];
extern unsigned char DAT_1413033d0[];
extern unsigned char DAT_142d8e868[];
extern unsigned char DAT_142d8e850[];
extern unsigned char DAT_142d11070[];
extern uint64_t DAT_145adcbb0;

uint64_t FUN_1412ea580(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8e880);
    *reinterpret_cast<uint64_t*>((arg1 + 0xa8) - 0xa0) = reinterpret_cast<uintptr_t>(DAT_142d8e898);
    *reinterpret_cast<uint64_t*>((arg1 + 0xa8) - 0x98) = reinterpret_cast<uintptr_t>(DAT_142d8e8b0);
    FUN_1412fa0c0((arg1 + 0xa8), reinterpret_cast<uintptr_t>(DAT_1413033f0), 1);
    FUN_1412f9fa0(arg1 + 0x70, reinterpret_cast<uintptr_t>(DAT_1413033e0), 1);
    FUN_1412f9e80(arg1 + 0x38, reinterpret_cast<uintptr_t>(DAT_1413033d0), 1);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value7 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d8e868);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8e850);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d11070);
        DAT_145adcbb0 = 0;
        return reinterpret_cast<uintptr_t>(DAT_142d11070);
    }
    const uint32_t atomicValue8 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue8 != 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d8e868);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8e850);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d11070);
        DAT_145adcbb0 = 0;
        return reinterpret_cast<uintptr_t>(DAT_142d11070);
    }
    reinterpret_cast<DispatchInterface1412ea580_82*>(value7)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d8e868);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8e850);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d11070);
    DAT_145adcbb0 = 0;
    return reinterpret_cast<uintptr_t>(DAT_142d11070);
}
}   // namespace f4m_1412ea580

// @f4 0x1412ea640
namespace f4m_1412ea640 {
extern "C" void FUN_140436010(void* self);
extern "C" void FUN_140436830(void* self);
extern "C" void FUN_1404384c0(void* self);

extern "C" void FUN_1412ea640(void* self)
{
    FUN_140436010(self);
    void* arg = (self != nullptr) ? reinterpret_cast<uint8_t*>(self) + 8 : nullptr;
    FUN_140436830(arg);
    void* result = (self != nullptr) ? reinterpret_cast<uint8_t*>(self) + 0x10 : nullptr;
    FUN_1404384c0(result);
}
}   // namespace f4m_1412ea640

// @f4 0x1412ea690
namespace f4m_1412ea690 {
extern "C" void FUN_140436040(void* self);
extern "C" void FUN_140436860(void* self);
extern "C" void FUN_1404384f0(void* self);

extern "C" void FUN_1412ea690(void* self)
{
    FUN_140436040(self);
    void* arg = (self != nullptr) ? reinterpret_cast<uint8_t*>(self) + 8 : nullptr;
    FUN_140436860(arg);
    void* result = (self != nullptr) ? reinterpret_cast<uint8_t*>(self) + 0x10 : nullptr;
    FUN_1404384f0(result);
}
}   // namespace f4m_1412ea690

// @f4 0x1412eae70
namespace f4m_1412eae70 {
class HandleChecker
{
public:
    virtual void V0();
    virtual bool Check(uint32_t aType, uint64_t ahHandle);
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual uint64_t GetHandle();
};

class IVirtualMachine
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual HandleChecker* GetHandlePolicy();
};

class CombatEventHandler
{
public:
    bool ValidHitTarget(uint64_t ahTarget);

    void* pad[4];
    IVirtualMachine* pVM;
};

// src: PC_PDB_2019 0x1412eae70
bool CombatEventHandler::ValidHitTarget(uint64_t ahTarget)
{
    HandleChecker* policy = pVM->GetHandlePolicy();
    bool bValid = ahTarget != policy->GetHandle();
    if (bValid)
        bValid = policy->Check(0x40, ahTarget) || policy->Check(0xa1, ahTarget) || policy->Check(0xa5, ahTarget);
    return bValid;
}
}   // namespace f4m_1412eae70

// @f4 0x1412eaf00
namespace f4m_1412eaf00 {
// src: PC_PDB_2019 0x1412eaf00
// GameScript::CombatEventHandler::ValidHitCauseFilter (Game/Script/EventHandlers/BGSGameScriptCombatEventHandler.cpp):
// whether a hit-event filter handle names something that can cause a hit (no filter, a bound object, a reference,
// a keyword, faction or form list, or a script of one of the two accepted handle types).

class TESObjectREFR;

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IObjectHandlePolicy; slot names from GameScript::HandlePolicy's vtable)
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();                                                         // 00
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const;        // 01
        virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& arType) const;       // 02
        virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const;                           // 03
        virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const;                  // 04
        virtual bool Unk_05(unsigned __int64 ahHandle);                                          // 05
        virtual unsigned __int64 EmptyHandle() const;                                            // 06
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject) const;   // 07
        virtual void Unk_08();                                                                   // 08
        virtual unsigned __int64 GetParentHandle(unsigned __int64 ahHandle) const;              // 09
        virtual void Unk_0A();                                                                   // 0a
        virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64 ahHandle) const;        // 0b
        virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 ahHandle) const; // 0c
    };

    // src: PC_PDB_2019 (BSScript::IVirtualMachine, reduced)
    class IVirtualMachine
    {
    public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual BSScript::IObjectHandlePolicy& GetObjectHandlePolicy();   // 33
    };
}

// src: PC_PDB_2019 (TESForm, reduced; slots 46-51 = IsBoundObject, IsObject, IsMagicItem, IsWater, IsReference x2)
class TESForm
{
public:
    enum FormType
    {
        kKYWD = 0x04,
        kFACT = 0x0e,
        kFLST = 0x5e
    };

    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual bool IsBoundObject() const;   // 2e
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual TESObjectREFR* IsReference();   // 32

    char pad08[0x1a - 0x8];
    unsigned char formType;   // 1a
};

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
    // src: PC_PDB_2019 (GameScript::CombatEventHandler, reduced)
    class CombatEventHandler
    {
    public:
        bool ValidHitCauseFilter(unsigned __int64 ahFilter);

        void* sinks[3];                                         // 00 (three BSTEventSink bases)
        char singleton[0x8];                                    // 18 (BSTSingletonSDM base)
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;         // 20
    };
}

bool GameScript::CombatEventHandler::ValidHitCauseFilter(unsigned __int64 ahFilter)
{
    BSScript::IObjectHandlePolicy& handlePolicy = pVM->GetObjectHandlePolicy();
    bool bValid = ahFilter == handlePolicy.EmptyHandle();
    if (!bValid) {
        TESForm* pForm = (TESForm*)handlePolicy.GetObjectForHandle(0, ahFilter);
        if (pForm) {
            int type = pForm->formType;
            bValid = type == TESForm::kFLST || type == TESForm::kKYWD || type == TESForm::kFACT || pForm->IsBoundObject() ||
                pForm->IsReference() != 0;
        } else {
            unsigned int ehandleType = 0;
            if (handlePolicy.GetHandleType(ahFilter, ehandleType))
                bValid = ehandleType == 0xa1 || ehandleType == 0xa5;
        }
    }
    return bValid;
}
}   // namespace f4m_1412eaf00
