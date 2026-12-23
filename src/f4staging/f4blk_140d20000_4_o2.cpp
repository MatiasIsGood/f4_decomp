// src/f4staging/f4blk_140d20000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x140d24080
namespace f4m_140d24080 {
void FUN_140c4ede0(void*, bool);
void FUN_140c8ade0(void*);
uint8_t FUN_140d23f40(void*);

void FUN_140d24080(void* object)
{
    if (FUN_140d23f40(object) == 0) {
        FUN_140c4ede0(object, true);
        return;
    }
    FUN_140c8ade0(object);
}
}   // namespace f4m_140d24080

// @f4 0x140d24120
namespace f4m_140d24120 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d24120(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d24120

// @f4 0x140d24170
namespace f4m_140d24170 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void FUN_14000e040(AssetRegistry* registry, Asset* asset);

bool FUN_140d24170(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        FUN_14000e040(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_140d24170

// @f4 0x140d241c0
namespace f4m_140d241c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    uint8_t pad18[0xe8];
    void* m100; // +0x100
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void* vf65(int, unsigned char);
    uint8_t pad8[0x8];
    unsigned int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
    uint8_t pad19[0x1];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0xd5];
    void* mf0; // +0xf0
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object4* DAT_145a73d18;
extern void* DAT_145a73d30;
void* FUN_14000ac90(void*, void*);
void* FUN_14008e2c0(void*, void*, unsigned char);
void* FUN_140127fd0(void*);
void* FUN_140153940(void*);
Object3* FUN_140411410(void*, void*);
void* FUN_140435e20(int);
void* FUN_140480de0(void*);
void* FUN_1405b3f00(void*);
void* FUN_140d253f0(void*, Object3*, void*);
unsigned char FUN_140da4330(void*);
void* FUN_142809160(int, int);

void FUN_140d241c0(void* apArg1)
{
    Object* tmp;
    int tmp2;
    tmp = 0;
    FUN_14000ac90(apArg1, &tmp);
    void* value22 = 0;
    void* value23 = tmp;
    if (tmp != 0)
    {
        void* value17 = 0;
        Object5* value18 = (Object5*)tmp;
        if (tmp->m14 != 0)
        {
            Object2* value2 = (Object2*)tmp;
            FUN_14008e2c0(tmp->m100, tmp, 1);
            FUN_140480de0(value2);
            if (value2->mf0 != 0)
            {
                if ((((uint8_t)(value2->m10 >> 14) & 1)) == 0)
                {
                    FUN_142809160(value2->m14, 0);
                }
            }
            void* value9 = (value2->m1a == 0x41 ? value2 : 0);
            if ((value2->m1a == 0x41 ? value2 : 0) != 0)
            {
                void* value6 = (value2->m1a == 0x41 ? value2 : 0);
                unsigned char result5 = FUN_140da4330((value2->m1a == 0x41 ? value2 : 0));
                if (result5 != 0)
                {
                    FUN_1405b3f00(value6);
                }
                value9 = value6;
            }
            if ((((uint8_t)(value2->m10 >> 14) & 1)) == 0 && (value2->m18 & 1) != 0)
            {
                FUN_140435e20(value2->m14);
            }
            FUN_140127fd0(apArg1);
            FUN_140153940(value2);
            value2->vf65(0, 1);
            Object4* value14 = DAT_145a73d18;
            Object3* result11 = (Object3*)(FUN_140411410(value2, &tmp2));
            if (result11->m0 != 0)
            {
                FUN_140d253f0(&value14->m8, result11, DAT_145a73d30);
            }
            value17 = value14;
            value18 = (Object5*)value2;
        }
        Object6* sub = (Object6*)&value18->m20;
        long result13 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result13 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value22 = value17;
        value23 = value18;
    }
}
}   // namespace f4m_140d241c0

// @f4 0x140d242f0
namespace f4m_140d242f0 {
extern void* DAT_145a73d18;
void FUN_140d249d0(void*, void*);

void FUN_140d242f0(void* apArg1)
{
    FUN_140d249d0(DAT_145a73d18, apArg1);
}
}   // namespace f4m_140d242f0

// @f4 0x140d24310
namespace f4m_140d24310 {
struct Object
{
    uint64_t unknown000;
};

struct GlobalObject
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

extern GlobalObject* DAT_145a73d18;
extern uint64_t DAT_145a73d20;

void FUN_140d25480(uint8_t* field, Object* object, uint64_t value);

void FUN_140d24310(Object* object)
{
    if (object->unknown000 == 0)
        return;
    FUN_140d25480(&DAT_145a73d18->unknown008, object, DAT_145a73d20);
}
}   // namespace f4m_140d24310

// @f4 0x140d24340
namespace f4m_140d24340 {
extern "C" {
    extern uint64_t DAT_145a73d18;
    extern uint64_t DAT_145a73d38;
    extern void FUN_140d256e0(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void FUN_140d24340(void* rcx) {
    if (*(uint64_t*)rcx != 0) {
        uint64_t base = DAT_145a73d18;
        uint64_t r8 = DAT_145a73d38;
        uint64_t target_rcx = base + 8;

        FUN_140d256e0(target_rcx, (uint64_t)rcx, r8);
    }
}
}   // namespace f4m_140d24340

// @f4 0x140d24370
namespace f4m_140d24370 {
extern "C" {
    extern uint64_t DAT_145a73d18;
    extern uint64_t DAT_145a73d48;
    extern void FUN_140d25650(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void FUN_140d24370(void* rcx) {
    if (*(uint64_t*)rcx != 0) {
        uint64_t base = DAT_145a73d18;
        uint64_t r8 = DAT_145a73d48;
        uint64_t target_rcx = base + 8;

        FUN_140d25650(target_rcx, (uint64_t)rcx, r8);
    }
}
}   // namespace f4m_140d24370

// @f4 0x140d243a0
namespace f4m_140d243a0 {
extern "C" {
    extern uint64_t DAT_145a73d18;
    extern uint64_t DAT_145a73d40;
    extern void FUN_140d25520(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void FUN_140d243a0(void* rcx) {
    if (*(uint64_t*)rcx != 0) {
        uint64_t base = DAT_145a73d18;
        uint64_t r8 = DAT_145a73d40;
        uint64_t target_rcx = base + 8;

        FUN_140d25520(target_rcx, (uint64_t)rcx, r8);
    }
}
}   // namespace f4m_140d243a0

// @f4 0x140d243d0
namespace f4m_140d243d0 {
extern "C" {
    extern uint64_t DAT_145a73d18;
    extern uint64_t DAT_145a73d50;
    extern void FUN_140d25780(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void FUN_140d243d0(void* rcx) {
    if (*(uint64_t*)rcx != 0) {
        uint64_t base = DAT_145a73d18;
        uint64_t r8 = DAT_145a73d50;
        uint64_t target_rcx = base + 8;

        FUN_140d25780(target_rcx, (uint64_t)rcx, r8);
    }
}
}   // namespace f4m_140d243d0

// @f4 0x140d24400
namespace f4m_140d24400 {
extern "C" {
    extern uint64_t DAT_145a73d18;
    extern uint64_t DAT_145a73d58;
    extern void FUN_140d255b0(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void FUN_140d24400(void* rcx) {
    if (*(uint64_t*)rcx != 0) {
        uint64_t base = DAT_145a73d18;
        uint64_t r8 = DAT_145a73d58;
        uint64_t target_rcx = base + 8;

        FUN_140d255b0(target_rcx, (uint64_t)rcx, r8);
    }
}
}   // namespace f4m_140d24400

// @f4 0x140d24430
namespace f4m_140d24430 {
struct FUN_140d24430_Target;
struct FUN_140d24430_Manager;

void FUN_140d24b50(FUN_140d24430_Manager* manager, FUN_140d24430_Target* target);

extern FUN_140d24430_Manager* DAT_145a73d18;

// Forwards the target to the global manager.
void FUN_140d24430(FUN_140d24430_Target* target)
{
    FUN_140d24b50(DAT_145a73d18, target);
}
}   // namespace f4m_140d24430

// @f4 0x140d24450
namespace f4m_140d24450 {
struct HandleList;

// Owner of a handle list stored after its first pointer-sized member.
struct HandleOwner
{
    void* header;
    HandleList* list;
};

extern HandleOwner* DAT_145a73d18;
extern void* DAT_145a73d68;

void FUN_140d25360(HandleList** list, void** entry, void* context);

// Hands a non-empty entry over to the global owner's list.
void FUN_140d24450(void** entry)
{
    if (*entry)
        FUN_140d25360(&DAT_145a73d18->list, entry, DAT_145a73d68);
}
}   // namespace f4m_140d24450

// @f4 0x140d24480
namespace f4m_140d24480 {
// src: PC_PDB_2019 0x140d24480
extern float DAT_14378abb0;       // per-frame deferred delete budget (ms)
extern const float DAT_142c49180; // 2.0f
extern float DAT_143845850;       // timer ticks per ms

class MemoryLevelManager
{
public:
    char pad00[0x11];
    bool bLowMemory; // +0x11
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BSPrecisionTimer { public: static __int64 GetTimer(); };

class IDDQueue
{
public:
    virtual ~IDDQueue();
    virtual bool Process_140d24480();   // slot 1
    virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void Flush_140d24480();     // slot 6
};

template <class T> class BSTArray_140d24480
{
public:
    T* begin() const { return uiSize == 0 ? NULL : pData; }
    T* end() const { return uiSize == 0 ? NULL : pData + uiSize; }
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
};

struct DDQueueCollection_140d24480
{
    void FUN_140d24e80(); // `anonymous namespace'::DDQueueCollection::SendQueueUpdates
    char pad00[0x10];
    BSTArray_140d24480<IDDQueue*> QueuesA; // +0x10
};
extern DDQueueCollection_140d24480* DAT_145a73d18; // DDQueueCollection::pinstanceS

namespace DeferredDeleter {

void Update()
{
    float fBudget = DAT_14378abb0;
    if (BSTSingletonImplicit<MemoryLevelManager>::QInstance().bLowMemory)
        fBudget *= DAT_142c49180;
    DDQueueCollection_140d24480* pCollection = DAT_145a73d18;
    pCollection->FUN_140d24e80();
    __int64 iStart = BSPrecisionTimer::GetTimer();
    __int64 iBudget = (__int64)(DAT_143845850 * fBudget);
    do
    {
        bool bMore = false;
        for (IDDQueue* pQueue : pCollection->QueuesA)
            bMore = pQueue->Process_140d24480() || bMore;
        if (!bMore)
            break;
    } while (BSPrecisionTimer::GetTimer() - iStart <= iBudget);
    for (IDDQueue* pQueue : pCollection->QueuesA)
        pQueue->Flush_140d24480();
}

}
}   // namespace f4m_140d24480

// @f4 0x140d245a0
namespace f4m_140d245a0 {
extern char* DAT_145a73d48;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d245a0()
{
    char* value1 = DAT_145a73d48;
    for (;;) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(value1))[1](value1);
        if (result3 == 0) {
            break;
        }
        continue;
    }
}
}   // namespace f4m_140d245a0

// @f4 0x140d245d0
namespace f4m_140d245d0 {
extern void* DAT_145a73d18;
void FUN_140d24cc0(void*);

void FUN_140d245d0()
{
    FUN_140d24cc0(DAT_145a73d18);
}
}   // namespace f4m_140d245d0

// @f4 0x140d245f0
namespace f4m_140d245f0 {
extern char* DAT_145a73d18;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d245f0(uint8_t arg0)
{
    char* value1 = DAT_145a73d18;
    *reinterpret_cast<uint8_t*>((value1 + 0x88)) = arg0;
}
}   // namespace f4m_140d245f0

// @f4 0x140d24610
namespace f4m_140d24610 {
// True when any object registered with the global manager (DAT_145a73d18, array at +0x10) answers true from its
// virtual slot 3. Real name unknown.

class Registered140d24610
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool IsActive();
};

struct Manager140d24610
{
    Registered140d24610** begin() { Registered140d24610** p = 0; if (size) p = items; return p; }
    Registered140d24610** end() { Registered140d24610** p = 0; if (size) p = items + size; return p; }

    char unk00[0x10];
    Registered140d24610** items;   // 10
    uint32_t capacity;             // 18
    uint32_t pad1c;                // 1c
    uint32_t size;                 // 20
};

extern Manager140d24610* DAT_145a73d18;

bool FUN_140d24610()
{
    Manager140d24610* manager = DAT_145a73d18;
    bool active = false;
    for (Registered140d24610** it = manager->begin(), **last = manager->end(); it != last; ++it) {
        active = (*it)->IsActive();
        if (active)
            break;
    }
    return active;
}
}   // namespace f4m_140d24610

// @f4 0x140d246c0
namespace f4m_140d246c0 {
char* FUN_140d28ae0(char*);
char* FUN_140d261c0(char*);
char* FUN_140d26270(char*);
char* FUN_140d266d0(char*);
char* FUN_140d26110(char*);
char* FUN_140d26320(char*);
char* FUN_140d267e0(char*);
char* FUN_140d26620(char*);
char* FUN_140d263d0(char*);
char* FUN_140d26570(char*);
char* FUN_140d26480(char*);
extern char DAT_145a73d70[];
extern char DAT_145a73e00[];
extern char DAT_145a74d80[];
extern char DAT_145a75d00[];
extern char DAT_145a89e00[];
extern char DAT_145a8ad80[];
extern char DAT_145a8bd00[];
extern char DAT_145aa0a80[];
extern char DAT_145aa1a00[];
extern char DAT_145aa2980[];
extern char DAT_145aa3400[];
extern char* DAT_145a73d18;
extern char* DAT_145a73d20;
extern char* DAT_145a73d28;
extern char* DAT_145a73d30;
extern char* DAT_145a73d38;
extern char* DAT_145a73d40;
extern char* DAT_145a73d48;
extern char* DAT_145a73d50;
extern char* DAT_145a73d58;
extern char* DAT_145a73d60;
extern char* DAT_145a73d68;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d246c0()
{
    char* value1 = DAT_145a73d18;
    if (value1 == 0) {
        char* result2 = FUN_140d28ae0(DAT_145a73d70);
        DAT_145a73d18 = result2;
    }
    char* value3 = DAT_145a73d20;
    if (value3 == 0) {
        char* result4 = FUN_140d261c0(DAT_145a73e00);
        DAT_145a73d20 = result4;
    }
    char* value5 = DAT_145a73d28;
    if (value5 == 0) {
        char* result6 = FUN_140d26270(DAT_145a74d80);
        DAT_145a73d28 = result6;
    }
    char* value7 = DAT_145a73d30;
    if (value7 == 0) {
        char* result8 = FUN_140d266d0(DAT_145a75d00);
        DAT_145a73d30 = result8;
    }
    char* value9 = DAT_145a73d38;
    if (value9 == 0) {
        char* result10 = FUN_140d26110(DAT_145a89e00);
        DAT_145a73d38 = result10;
    }
    char* value11 = DAT_145a73d40;
    if (value11 == 0) {
        char* result12 = FUN_140d26320(DAT_145a8ad80);
        DAT_145a73d40 = result12;
    }
    char* value13 = DAT_145a73d48;
    if (value13 == 0) {
        char* result14 = FUN_140d267e0(DAT_145a8bd00);
        DAT_145a73d48 = result14;
    }
    char* value15 = DAT_145a73d50;
    if (value15 == 0) {
        char* result16 = FUN_140d26620(DAT_145aa0a80);
        DAT_145a73d50 = result16;
    }
    char* value17 = DAT_145a73d58;
    if (value17 == 0) {
        char* result18 = FUN_140d263d0(DAT_145aa1a00);
        DAT_145a73d58 = result18;
    }
    char* value19 = DAT_145a73d60;
    if (value19 == 0) {
        char* result20 = FUN_140d26570(DAT_145aa2980);
        DAT_145a73d60 = result20;
    }
    char* value21 = DAT_145a73d68;
    if (value21 == 0) {
        char* result22 = FUN_140d26480(DAT_145aa3400);
        DAT_145a73d68 = result22;
    }
}
}   // namespace f4m_140d246c0

// @f4 0x140d24810
namespace f4m_140d24810 {
extern char* DAT_145a73d18;
extern char* DAT_145a73d20;
extern char* DAT_145a73d28;
extern char* DAT_145a73d30;
extern char* DAT_145a73d38;
extern char* DAT_145a73d40;
extern char* DAT_145a73d48;
extern char* DAT_145a73d50;
extern char* DAT_145a73d58;
extern char* DAT_145a73d60;
extern char* DAT_145a73d68;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d24810()
{
    char* value1 = DAT_145a73d20;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 0);
        DAT_145a73d20 = 0;
    }
    char* value4 = DAT_145a73d28;
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 0);
        DAT_145a73d28 = 0;
    }
    char* value7 = DAT_145a73d30;
    if (value7 != 0) {
        char* value8 = *reinterpret_cast<char**>(value7);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value7))[0](value7, 0);
        DAT_145a73d30 = 0;
    }
    char* value10 = DAT_145a73d38;
    if (value10 != 0) {
        char* value11 = *reinterpret_cast<char**>(value10);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value10))[0](value10, 0);
        DAT_145a73d38 = 0;
    }
    char* value13 = DAT_145a73d40;
    if (value13 != 0) {
        char* value14 = *reinterpret_cast<char**>(value13);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value13))[0](value13, 0);
        DAT_145a73d40 = 0;
    }
    char* value16 = DAT_145a73d48;
    if (value16 != 0) {
        char* value17 = *reinterpret_cast<char**>(value16);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value16))[0](value16, 0);
        DAT_145a73d48 = 0;
    }
    char* value19 = DAT_145a73d50;
    if (value19 != 0) {
        char* value20 = *reinterpret_cast<char**>(value19);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value19))[0](value19, 0);
        DAT_145a73d50 = 0;
    }
    char* value22 = DAT_145a73d58;
    if (value22 != 0) {
        char* value23 = *reinterpret_cast<char**>(value22);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value22))[0](value22, 0);
        DAT_145a73d58 = 0;
    }
    char* value25 = DAT_145a73d60;
    if (value25 != 0) {
        char* value26 = *reinterpret_cast<char**>(value25);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value25))[0](value25, 0);
        DAT_145a73d60 = 0;
    }
    char* value28 = DAT_145a73d68;
    if (value28 != 0) {
        char* value29 = *reinterpret_cast<char**>(value28);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value28))[0](value28, 0);
        DAT_145a73d68 = 0;
    }
    char* value31 = DAT_145a73d18;
    if (value31 != 0) {
        char* value32 = *reinterpret_cast<char**>(value31);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value31))[0](value31, 0);
        DAT_145a73d18 = 0;
    }
}
}   // namespace f4m_140d24810

// @f4 0x140d24950
namespace f4m_140d24950 {
extern void* DAT_145a73d18;
void FUN_14073d4e0(void*, void*);

void FUN_140d24950(void* apArg1)
{
    FUN_14073d4e0(apArg1, DAT_145a73d18);
}
}   // namespace f4m_140d24950

// @f4 0x140d24970
namespace f4m_140d24970 {
struct Type_1458cf080;

struct Type_1458cf080
{
	char pad00[0x100d];
	unsigned char u100d;
};

extern Type_1458cf080* DAT_1458cf080;
unsigned char FUN_1403f4da0();

unsigned char FUN_140d24970()
{
	unsigned char r0 = FUN_1403f4da0();
	if ((unsigned char)r0)
	{
	Type_1458cf080* v0 = DAT_1458cf080;
	if (v0)
	{
	if (!v0->u100d)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140d24970

// @f4 0x140d249d0
namespace f4m_140d249d0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

class TESBoundObject : public TESForm
{
};

class TESDataHandler
{
public:
    void ReleaseForm(TESForm* apForm);
};

extern TESDataHandler* DAT_1458cf080;

struct MemoryContextGuard
{
    int32_t iPrevious;

    void Enter(int32_t aiContext)
    {
        iPrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }

    void Leave()
    {
        DAT_146a8c9c0 = iPrevious;
    }
};

namespace BSTLocklessQueue
{
    template <class T, uint32_t SIZE, uint32_t UNKNOWN>
    class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Pop();
        uint64_t aStorage[SIZE * 2];
    };
}

template <class T>
class OverflowList
{
public:
    T* PushFront();
};

template <class T, int SIZE>
class QueueWithOverflow
{
public:
    void Push(const T& arItem)
    {
        T* pSlot = FreeQueue.Pop();
        if (pSlot)
        {
            *pSlot = arItem;
            ActiveQueue.Add(pSlot);
            return;
        }
        BSAutoLock<BSSpinLock> lock(OverflowLock);
        T* pOverflow = Overflow.PushFront();
        if (pOverflow)
        {
            *pOverflow = arItem;
        }
    }

    T aItems[SIZE];
    BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0> ActiveQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0> FreeQueue;
    BSSpinLock OverflowLock;
    OverflowList<T> Overflow;
};

class CleanupQueueBaseObject
{
public:
    void* pVftable;
    void* pSingletonBase;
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
    QueueWithOverflow<TESBoundObject*, 64> ItemQueue;
};

extern CleanupQueueBaseObject* DAT_145a73d28;

class IDDQueueCollection
{
public:
    virtual bool QueueingEnabled() const = 0;
};

class PositionPlayerEventSink
{
public:
    virtual ~PositionPlayerEventSink();
};

namespace
{
    class DDQueueCollection : public PositionPlayerEventSink, public IDDQueueCollection
    {
    public:
        void Add(TESBoundObject* apObject);
    };
}

// src: PC_PDB_2019 0x140d249d0
void DDQueueCollection::Add(TESBoundObject* apObject)
{
    if (apObject)
    {
        CleanupQueueBaseObject* pQueue = DAT_145a73d28;
        if (QueueingEnabled())
        {
            MemoryContextGuard guard;
            guard.Enter(0x56);
            pQueue->ItemQueue.Push(apObject);
            guard.Leave();
        }
        else
        {
            MemoryContextGuard guard;
            guard.Enter(0x56);
            DAT_1458cf080->ReleaseForm(apObject);
            delete apObject;
            guard.Leave();
        }
    }
}
}   // namespace f4m_140d249d0

// @f4 0x140d24c50
namespace f4m_140d24c50 {
class Element
{
public:
    virtual bool unknown000();
    virtual bool unknown008();
};

class Container
{
public:
    bool FUN_140d24c50();

    uint8_t unknown000[0x10];
    Element** items;
    uint8_t unknown018[0x8];
    uint32_t count;
    uint8_t unknown024[0x4];
};

bool Container::FUN_140d24c50()
{
    bool result = false;
    Element** begin = count == 0 ? 0 : items;
    Element** end = count == 0 ? 0 : items + count;
    for (Element** element = begin; element != end; ++element)
    {
        Element* item = *element;
        if (item->unknown008() || result)
            result = true;
    }
    return result;
}
}   // namespace f4m_140d24c50

// @f4 0x140d24cc0
namespace f4m_140d24cc0 {
class DeferredQueue
{
public:
    virtual void Slot0();
    virtual bool Process();     // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Delete();      // 0x30
};

namespace {

class DDQueueCollection
{
public:
    void DeleteAll();

    char pad00[0x10];
    DeferredQueue** data;       // 0x10
    uint32_t capacity;          // 0x18
    uint32_t pad1c;
    uint32_t size;              // 0x20
};

// src: PC_PDB_2019 0x140d24cc0
void DDQueueCollection::DeleteAll()
{
    bool pending;
    do
    {
        pending = false;
        DeferredQueue** it = size == 0 ? 0 : data;
        DeferredQueue** last = size == 0 ? 0 : data + size;
        for (; it != last; ++it)
        {
            pending = (*it)->Process() || pending;
        }
    } while (pending);

    DeferredQueue** it = size == 0 ? 0 : data;
    DeferredQueue** last = size == 0 ? 0 : data + size;
    for (; it != last; ++it)
        (*it)->Delete();
}

}
}   // namespace f4m_140d24cc0

// @f4 0x140d24d80
namespace f4m_140d24d80 {
extern char* DAT_145a73d48;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d24d80()
{
    char* value1 = DAT_145a73d48;
    for (;;) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(value1))[1](value1);
        if (result3 == 0) {
            break;
        }
        continue;
    }
}
}   // namespace f4m_140d24d80

// @f4 0x140d24db0
namespace f4m_140d24db0 {
// src: PDB 1.10.155
class IGCQueue
{
public:
	virtual ~IGCQueue();
	virtual bool PumpQueue();
	virtual const char* GetName();
	virtual bool HasItems();
};

// src: PDB 1.10.155
template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase
{
	T* data() const { return static_cast<T*>(Allocator::data); }
	uint32_t size() const { return BSTArrayBase::size; }
	bool empty() const { return size() == 0; }
	T* begin() const { return empty() ? nullptr : data(); }
	T* end() const { return empty() ? nullptr : data() + size(); }
};

// src: PDB 1.10.155
struct IDDQueueCollection
{
	void* vftable;
	BSTArray<IGCQueue*> QueuesToPumpA;
};

// src: PDB 1.10.155
struct DDQueueCollection
{
	void* pStatusEventSource;           // 0x00  BSTEventSource<DeferredDeleter::QueueStatusEvent>
	IDDQueueCollection queueCollection; // 0x08
	bool bDefferedDeleteEnabled;        // 0x28

	bool HasItemsToDelete() const;      // src: PC_PDB_2019 0x140d24db0
};

// True when any queue the collection pumps still holds work.
bool DDQueueCollection::HasItemsToDelete() const
{
	const BSTArray<IGCQueue*>& queues = queueCollection.QueuesToPumpA;
	IGCQueue** pBuffer = queues.begin();
	IGCQueue** pEnd = queues.end();

	bool bHasItems = false;
	while (pBuffer != pEnd)
	{
		bHasItems = (*pBuffer)->HasItems();
		if (bHasItems)
			break;
		++pBuffer;
	}

	return bHasItems;
}
}   // namespace f4m_140d24db0

// @f4 0x140d24e20
namespace f4m_140d24e20 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
};

class Object
{
public:
    uint8_t unknown000[0x10];
    Element** elements;
    uint8_t unknown018[0x8];
    uint32_t count;
};

void FUN_140d24e20(Object* object)
{
    Element** current = object->count == 0 ? 0 : object->elements;
    Element** end = object->count == 0 ? 0 : object->elements + object->count;
    for (; current != end; ++current)
        (*current)->unknown030();
}
}   // namespace f4m_140d24e20

// @f4 0x140d24f80
namespace f4m_140d24f80 {
void FUN_140d24cc0();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d24f80(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    if (value1 == 3) {
        FUN_140d24cc0();
    }
    return 0;
}
}   // namespace f4m_140d24f80

// @f4 0x140d24fb0
namespace f4m_140d24fb0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d24fb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d24fb0
