// src/f4staging/f4blk_141cf0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x141cf6000
namespace f4m_141cf6000 {
class BSProceduralLightningController;

void FUN_141cf6000(BSProceduralLightningController*)
{
}
}   // namespace f4m_141cf6000

// @f4 0x141cf6010
namespace f4m_141cf6010 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32(__int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual __int64 s4(__int64);
};
struct vc2 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual __int64 s8();
};
struct vc3 {
    virtual void s0();
    virtual void s1();
};

void FUN_141b10830(__int64, __int64, int);
void FUN_141ba6f70();

struct Hold16 { __int64 p; __int64 q; };
inline Hold16 hold16(__int64 p) { Hold16 r; r.p = p; r.q = 0; return r; }

void FUN_141cf6010(__int64 a0, __int64 a1)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1024;
    __int64 v1038;
    unsigned int v1039;
    __int64 v1040;
    __int64 v1054;
    unsigned int v1055;
    __int64 v1056;
    int v_lh0;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    __int64 v1060;
    __int64 v1065;
    __int64 v1066;
    __int64 v1072;
    __int64 v1081;
    __int64 v1082;
    __int64 v1088;
    __int64 v1097;
    __int64 v1098;
    __int64 v1113;
    __int64 v1114;
    __int64 t9;
    __int64 t10;
    __int64 t28;
    __int64 t33;
    __int64 t37;
    int t39;
    __int64 t43;
    int t45;
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)((__int64)(a0));
    FUN_141ba6f70();
    v1020 = (__int64)(v1006 + (__int64)296);
    v1021 = (unsigned int)((int)9);
    do {
        v1022 = (__int64)(*(__int64*)((char*)(v1020)));
        if (v1022 != (__int64)0) {
            (*(__int64*)((char*)(v1022)));
            v1024 = (__int64)(v1005);
            ((vc0*)(v1022))->s32((__int64)(v1024));
        }
        v1020 = (__int64)(v1020 + (__int64)8);
        v1021 = (__int64)(v1021 - (__int64)1);
    } while (v1021 != (__int64)0);
    v1038 = (__int64)((__int64)&v_lh0);
    v1039 = (unsigned int)((unsigned int)0);
    v1040 = (__int64)(v1006);
    FUN_141b10830((__int64)(v1038), (__int64)(v1040), (int)((int)(v1039)));
    v1054 = (__int64)(*(__int64*)((char*)(v1005) + 40));
    if (v1054 != (__int64)0) {
        v1055 = (unsigned int)(*(int*)((char*)(v1005) + 12));
        v1056 = (unsigned int)(v_lh0);
        v1057 = (unsigned int)(v1055 - (unsigned int)1);
        v1058 = (__int64)(v1057 & v1056);
        t9 = (__int64)(v1058 << (int)1);
        v1059 = (__int64)(v1058 + t9);
        t10 = (__int64)(v1059 << (int)3);
        v1060 = (__int64)(v1054 + t10);
        if (v1060 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1060) + 16) != v1021) {
                L141cf6094:;
                if ((__int64)*(__int64*)((char*)(v1060)) != v1006) {
                    v1060 = (__int64)(*(__int64*)((char*)(v1060) + 16));
                    if (v1060 == (__int64)0) goto L141cf6167;
                    if (v1060 != (__int64)*(__int64*)((char*)(v1005) + 24)) goto L141cf6094;
                    return;
                }
                if (hold16(v1060).p != (__int64)0) {
                    v1065 = (__int64)(*(__int64*)((char*)(v1060) + 8));
                    if (v1065 != (__int64)0) {
                        if ((__int64)*(__int64*)((char*)(v1065) + 56) != (__int64)0) {
                            v1066 = (__int64)(*(__int64*)((char*)(v1006) + 56));
                            if (v1066 != (__int64)0) {
                                (*(__int64*)((char*)(v1066)));
                                v1072 = (__int64)((vc1*)(v1066))->s4((__int64)(v1054));
                                if (v1072 != (__int64)0) {
                                    if ((unsigned short)*(unsigned short*)((char*)(v1072) + 306) > (unsigned short)0) {
                                        v1081 = (__int64)(*(__int64*)((char*)(v1072) + 296));
                                        v1082 = (__int64)(*(__int64*)((char*)(v1081)));
                                        if (v1082 != (__int64)0) {
                                            (*(__int64*)((char*)(v1082)));
                                            v1088 = (__int64)((vc2*)(v1082))->s8();
                                            if (v1088 != (__int64)0) {
                                                v1097 = (__int64)(*(__int64*)((char*)(v1088) + 312));
                                                if (v1097 != (__int64)0) {
                                                    t28 = (__int64)((__int64)&*(int*)((char*)(v1097) + 8));
                                                    _InterlockedIncrement((long*)(t28));
                                                }
                                                v1098 = (__int64)(*(__int64*)((char*)(v1065) + 288));
                                                if (v1098 != v1097) {
                                                    if (v1097 != (__int64)0) {
                                                        t33 = (__int64)((__int64)&*(int*)((char*)(v1097) + 8));
                                                        _InterlockedIncrement((long*)(t33));
                                                    }
                                                    *(__int64*)((char*)(v1065) + 288) = (__int64)(v1097);
                                                    if (v1098 != (__int64)0) {
                                                        t37 = (__int64)((__int64)&*(int*)((char*)(v1098) + 8));
                                                        t39 = (int)_InterlockedDecrement((long*)(t37));
                                                        if (t39 == (int)0) {
                                                            (*(__int64*)((char*)(v1098)));
                                                            ((vc3*)(v1098))->s1();
                                                        }
                                                    }
                                                }
                                                if (v1097 != (__int64)0) {
                                                    t43 = (__int64)((__int64)&*(int*)((char*)(v1097) + 8));
                                                    t45 = (int)_InterlockedDecrement((long*)(t43));
                                                    if (t45 == (int)0) {
                                                        v1113 = (__int64)(*(__int64*)((char*)(v1097)));
                                                        v1114 = (__int64)(v1097);
                                                        ((void (*)(__int64))(*(__int64*)((char*)(v1113) + 8)))((__int64)(v1114));
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    L141cf6167:;
    return;
}
}   // namespace f4m_141cf6010

// @f4 0x141cf6180
namespace f4m_141cf6180 {
void FUN_141b94e70();

void FUN_141cf6180(void)
{
    FUN_141b94e70();
    return;
}
}   // namespace f4m_141cf6180

// @f4 0x141cf6190
namespace f4m_141cf6190 {
class NiAVObject;
class NiNode;

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();

    const char* pString;
};

// src: PC_PDB_2019 (BSTaskJobber, reduced)
class BSTaskJobber
{
public:
    BSTaskJobber(bool abAutoStart, unsigned int auiMaxTasks) throw();
    virtual ~BSTaskJobber();

    bool Initialize(const BSFixedString& arName, const BSFixedString& arThreadName, unsigned char aucPriority,
                    unsigned int auiThreadCount, bool abStart) throw();
};

extern const void* const DAT_142e33a60[];   // `anonymous namespace'::Jobber vftable

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::Jobber): the lightning task jobber
    class __declspec(novtable) Jobber : public BSTaskJobber
    {
    public:
        Jobber() throw() : BSTaskJobber(false, 32)
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142e33a60;
        }
    };
}

extern Jobber* DAT_14609bd58;   // BSTSingletonSDM<Jobber>::pinstanceS
extern char DAT_14609bd60[];    // its static buffer (cBuffer)

class NiAVObject;
extern void (*DAT_14609bd38)(NiAVObject*);           // QueueRemoveGeom
extern void (*DAT_14609bd40)(NiAVObject*, NiNode*);  // QueueAddGeom

// src: PC_PDB_2019 (BSProceduralLightningController, reduced)
class BSProceduralLightningController
{
public:
    static void InitSDM(void (*aRemoveFunc)(NiAVObject*), void (*aAddFunc)(NiAVObject*, NiNode*));
};

// src: PC_PDB_2019 0x141cf6190
void BSProceduralLightningController::InitSDM(void (*aRemoveFunc)(NiAVObject*), void (*aAddFunc)(NiAVObject*, NiNode*))
{
    DAT_14609bd38 = aRemoveFunc;
    DAT_14609bd40 = aAddFunc;
    MemoryContextScope scope(0x5c);
    Jobber* pJobber = DAT_14609bd58;
    if (!pJobber)
    {
        pJobber = new (DAT_14609bd60) Jobber();
        DAT_14609bd58 = pJobber;
    }
    pJobber->Initialize(BSFixedString("BSProceduralLightningController0"), BSFixedString("BSProceduralLightningController1"), 1, 2, true);
}
}   // namespace f4m_141cf6190

// @f4 0x141cf6280
namespace f4m_141cf6280 {
extern "C" void FUN_141b60de0(void* self);
extern "C" void* DAT_14609bd58;

extern "C" void FUN_141cf6280()
{
    FUN_141b60de0(DAT_14609bd58);
    void* obj = DAT_14609bd58;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*DestroyFunc)(void*, uint32_t);
        DestroyFunc destroy = reinterpret_cast<DestroyFunc>(vtable[0]);
        destroy(obj, 0);
        DAT_14609bd58 = nullptr;
    }
}
}   // namespace f4m_141cf6280

// @f4 0x141cf62c0
namespace f4m_141cf62c0 {
extern void* DAT_14609bd58;
void FUN_141b61050(void*);

void FUN_141cf62c0()
{
    FUN_141b61050(DAT_14609bd58);
}
}   // namespace f4m_141cf62c0

// @f4 0x141cf62e0
namespace f4m_141cf62e0 {
struct NiInterpolator
{
    virtual ~NiInterpolator();
    virtual void pad08();
    virtual void pad10();
    virtual void pad18();
    virtual void pad20();
    virtual void pad28();
    virtual void pad30();
    virtual void pad38();
    virtual void pad40();
    virtual void pad48();
    virtual void pad50();
    virtual void pad58();
    virtual void pad60();
    virtual void pad68();
    virtual void pad70();
    virtual void pad78();
    virtual void pad80();
    virtual void pad88();
    virtual void pad90();
    virtual void pad98();
    virtual void padA0();
    virtual void padA8();
    virtual void padB0();
    virtual void padB8();
    virtual void padC0();
    virtual void padC8();
    virtual void padD0();
    virtual void padD8();
    virtual void padE0();
    virtual void padE8();
    virtual void padF0();
    virtual void padF8();
    virtual void pad100();
    virtual void pad108();
    virtual void pad110();
    virtual void pad118();
    virtual void pad120();
    virtual void pad128();
    virtual void pad130();
    virtual void pad138();
    virtual void pad140();
    virtual void pad148();
    virtual void pad150();
    virtual void pad158();
    virtual bool GetValue(float fTime, uint32_t index, float& fValue);
};

class BSProceduralLightningController
{
public:
    void UpdateGenerationParams(float afScaledTime);

    uint8_t pad0[0x138];
    NiInterpolator* interp0;
    NiInterpolator* interp1;
    NiInterpolator* interp2;
    uint8_t pad150[0x20];
    uint16_t gen0;
    uint16_t gen1;
    uint16_t gen2;
};

// src: PC_PDB_2019 0x141cf62e0
void BSProceduralLightningController::UpdateGenerationParams(float afScaledTime)
{
    float finterpolatorVal = 0.0f;
    if (interp0 && interp0->GetValue(afScaledTime, 0, finterpolatorVal))
        gen0 = (uint16_t)(int64_t)finterpolatorVal;
    if (interp1 && interp1->GetValue(afScaledTime, 0, finterpolatorVal))
        gen1 = (uint16_t)(int64_t)finterpolatorVal;
    if (interp2 && interp2->GetValue(afScaledTime, 0, finterpolatorVal))
        gen2 = (uint16_t)(int64_t)finterpolatorVal;
}
}   // namespace f4m_141cf62e0

// @f4 0x141cf63a0
namespace f4m_141cf63a0 {
class FloatController
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual bool Update(float time, void* target, float& value);
};

struct ControllerOwner
{
    char field_0[0x150];
    FloatController* firstController;
    FloatController* secondController;
    FloatController* thirdController;
    FloatController* fourthController;
    char field_170[0x8];
    float firstValue;
    float secondValue;
    float thirdValue;
    float field_184;
    float fourthValue;
};

void FUN_141cf63a0(ControllerOwner* owner, float time)
{
    float value = 0.0f;
    if (owner->firstController && owner->firstController->Update(time, nullptr, value))
        owner->firstValue = value;
    if (owner->secondController && owner->secondController->Update(time, nullptr, value))
        owner->secondValue = value;
    if (owner->thirdController && owner->thirdController->Update(time, nullptr, value))
        owner->thirdValue = value;
    if (owner->fourthController && owner->fourthController->Update(time, nullptr, value))
        owner->fourthValue = value;
}
}   // namespace f4m_141cf63a0

// @f4 0x141cf6490
namespace f4m_141cf6490 {
uint64_t FUN_141cf7200(uint64_t, uint64_t);

uint64_t FUN_141cf6490(uint64_t arg1)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xa0);
    outputValue1 = value1;
    const uint64_t callResult1 = FUN_141cf7200((arg1 + 0x48), reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_141cf6490

// @f4 0x141cf64c0
namespace f4m_141cf64c0 {
struct Item_141cf64c0
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void* GetResult();
};

struct Group_141cf64c0
{
    char pad[0x128];
    Item_141cf64c0** items;
    char pad2[2];
    uint16_t count;
};

struct Provider_141cf64c0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Group_141cf64c0* GetGroup();
};

struct Owner_141cf64c0
{
    char pad[0x38];
    Provider_141cf64c0* provider;

    void* FUN_141cf64c0();
};

void* Owner_141cf64c0::FUN_141cf64c0()
{
    if (provider)
    {
        Group_141cf64c0* group = provider->GetGroup();
        if (group && group->count > 0)
        {
            Item_141cf64c0* item = *group->items;
            if (item)
                return item->GetResult();
        }
    }
    return 0;
}
}   // namespace f4m_141cf64c0

// @f4 0x141cf6510
namespace f4m_141cf6510 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_14609bd58;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for the created object; its constructor is FUN_141cf68e0.
class Created_FUN_141cf68e0
{
public:
    Created_FUN_141cf68e0(void* first, void* second) throw();
    virtual ~Created_FUN_141cf68e0();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() { if (_InterlockedDecrement(&refCount) == 0) delete this; }

    char pad08[0xbc - 0x8];
    volatile long refCount;    // 0xBC
    char padC0[0xd0 - 0xc0];
};

void FUN_141b60e90(void* queue, Created_FUN_141cf68e0* object);

template <class T>
struct Ptr_141cf6510
{
    Ptr_141cf6510& operator=(T* object)
    {
        if (object != ptr)
        {
            if (object)
                object->IncRef();
            if (ptr)
                ptr->DecRef();
            ptr = object;
        }
        return *this;
    }
    operator T*() const { return ptr; }
    T* ptr;
};

struct Owner_141cf6510
{
    char pad000[0x170];
    char first[0x8];                     // 0x170
    char second[0x8];                    // 0x178
    char pad180[0x198 - 0x180];
    Ptr_141cf6510<Created_FUN_141cf68e0> created;      // 0x198
};

void FUN_141cf6510(Owner_141cf6510* owner)
{
    if (!owner->created)
    {
        Created_FUN_141cf68e0* object = new Created_FUN_141cf68e0(owner->first, owner->second);
        owner->created = object;
        object->IncRef();
        FUN_141b60e90(DAT_14609bd58, object);
    }
}
}   // namespace f4m_141cf6510

// @f4 0x141cf65f0
namespace f4m_141cf65f0 {
class BSTasklet
{
public:
    virtual ~BSTasklet();
    char pad8[0xbc - 8];
    volatile long iRefCount;

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() { if (_InterlockedDecrement(&iRefCount) == 0) delete this; }
};

class BSProceduralLightningController
{
public:
    void SetTasklet(BSTasklet* apTasklet);

    char pad0[0x198];
    BSTasklet* spTasklet;
};

// src: PC_PDB_2019 0x141cf65f0
void BSProceduralLightningController::SetTasklet(BSTasklet* apTasklet)
{
    if (apTasklet != spTasklet)
    {
        if (apTasklet)
            apTasklet->IncRefCount();
        if (spTasklet)
            spTasklet->DecRefCount();
        spTasklet = apTasklet;
    }
}
}   // namespace f4m_141cf65f0

// @f4 0x141cf6660
namespace f4m_141cf6660 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cf5670();

void FUN_141cf6660(void)
{
    FUN_141cf5670();
    return;
}
}   // namespace f4m_141cf6660

// @f4 0x141cf6680
namespace f4m_141cf6680 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141cf6680(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141cf6680

// @f4 0x141cf6710
namespace f4m_141cf6710 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_141cf6710(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141cf6710

// @f4 0x141cf6730
namespace f4m_141cf6730 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_141cf6730(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_141cf6730

// @f4 0x141cf6760
namespace f4m_141cf6760 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141cf6760: construct the array allocator and base, then return it.
void* FUN_141cf6760(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141cf6760

// @f4 0x141cf6780
namespace f4m_141cf6780 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141cf6780: construct the array allocator and base, then return it.
void* FUN_141cf6780(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141cf6780

// @f4 0x141cf67c0
namespace f4m_141cf67c0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141CF67C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141CF67C0();
};

// Starts unlocked with empty lists.
LockedLists141CF67C0::LockedLists141CF67C0() : flag(false)
{
}
}   // namespace f4m_141cf67c0

// @f4 0x141cf68e0
namespace f4m_141cf68e0 {
uint64_t FUN_141b60b10();
uint64_t FUN_141cf69a0(uint64_t);

extern unsigned char DAT_142e33a48[];

uint64_t FUN_141cf68e0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_141b60b10();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e33a48);
    FUN_141cf69a0(arg1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0x90) = static_cast<uint64_t>(0);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x98) = value5;
    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(arg2 + 0x4);
    *reinterpret_cast<uint16_t*>(arg1 + 0x9c) = static_cast<uint16_t>(static_cast<uint32_t>(value7));
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa0) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg3 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa4) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa8) = value13;
    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(arg3 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xac) = value15;
    const uint32_t value17 = *reinterpret_cast<const uint32_t*>(arg3 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb0) = value17;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg3 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb4) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg3 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0xbc) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0xb8) = value21;
    *reinterpret_cast<uint8_t*>(arg1 + 0xbb) = 1;
    *reinterpret_cast<uint8_t*>(arg1 + 0xc0) = static_cast<uint8_t>(0);
    return arg1;
}
}   // namespace f4m_141cf68e0

// @f4 0x141cf69a0
namespace f4m_141cf69a0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A point or a direction in 3D.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// The point (0, 0, 0).  src: reasoned (.data)
extern NiPoint3 DAT_145c08da0;

namespace BSProceduralGeometry {
namespace Lightning {
// One bolt of procedural lightning.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Instance {
public:
    Instance();

    uint32_t seed;
    void* start;
    void* end;
    void* geometry;
    void* shader;
    void* effect;
    NiPoint3 offset;
    uint32_t age;
    bool alive;
    uint64_t unknown48;
    BSTArray segments;
};

// src: modding community (Buffout 4 PDB)
Instance::Instance() : seed(0), start(0), end(0), geometry(0), shader(0), effect(0), offset(DAT_145c08da0), age(0), alive(true)
{
}
}
}
}   // namespace f4m_141cf69a0

// @f4 0x141cf6a20
namespace f4m_141cf6a20 {
extern "C" void FUN_141b60b70(void* self, uint32_t first, uint32_t second);
extern "C" uint8_t DAT_142e33a60[];
extern "C" void* DAT_14609bd58;

// The jobber object.  src: reasoned name
struct Jobber
{
    void* m_pVtable;       // 0x00
    uint8_t m_auGap08[0x50];
    uint8_t m_auBase58[1]; // 0x58
};

// src: reasoned name — initialises the jobber and registers its base pointer.
Jobber* FUN_141cf6a20(Jobber* self)
{
    FUN_141b60b70(self, 0, 0x20);

    uint8_t* base = self->m_auBase58;
    if (base)
        DAT_14609bd58 = base - 0x58;
    else
        DAT_14609bd58 = NULL;

    self->m_pVtable = DAT_142e33a60;
    return self;
}
}   // namespace f4m_141cf6a20

// @f4 0x141cf6ab0
namespace f4m_141cf6ab0 {
struct BSTEventSinkBSProceduralGeomEvent;  // BSTEventSink<BSProceduralGeomEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSProceduralGeomEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSProceduralGeomEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141cf6ab0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSProceduralGeomEventPtrArray::FUN_141cf6ab0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141cf6ab0

// @f4 0x141cf6af0
namespace f4m_141cf6af0 {
struct BSProceduralGeometry_Lightning_Instance_BranchInfo;  // BSProceduralGeometry::Lightning::Instance::BranchInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BSProceduralGeometry_Lightning_Instance_BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141cf6af0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSProceduralGeometry_Lightning_Instance_BranchInfoArray::FUN_141cf6af0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141cf6af0

// @f4 0x141cf6b50
namespace f4m_141cf6b50 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_141cf6b50(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_141cf6b50

// @f4 0x141cf6cc0
namespace f4m_141cf6cc0 {
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&heap);
    }
};

// An object whose array sits at +0x50.  src: reasoned name
struct ArrayOwner {
    char unknown000[0x50];
    HeapArray array;

    void FUN_141cf6cc0();
};

void FUN_141cd8fc0(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::FUN_141cf6cc0()
{
    array.Destroy();
    FUN_141cd8fc0(this);
}
}   // namespace f4m_141cf6cc0

// @f4 0x141cf6d20
namespace f4m_141cf6d20 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141cf6d20(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_141cf6d20

// @f4 0x141cf6d60
namespace f4m_141cf6d60 {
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
RefCell42a* FUN_141cf6d60(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_141cf6d60

// @f4 0x141cf6da0
namespace f4m_141cf6da0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141cf6da0(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_141cf6da0

// @f4 0x141cf6e60
namespace f4m_141cf6e60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cf5830(void*, int);

void* FUN_141cf6e60(void* apArg1, int apArg2)
{
    FUN_141cf5830(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cf6e60

// @f4 0x141cf6ec0
namespace f4m_141cf6ec0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cf6c40(void*, int);

void* FUN_141cf6ec0(void* apArg1, int apArg2)
{
    FUN_141cf6c40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cf6ec0

// @f4 0x141cf6f20
namespace f4m_141cf6f20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_14609bd58;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b60c30(void*, int);

void* FUN_141cf6f20(void* apArg1, int apArg2)
{
    DAT_14609bd58 = 0;
    FUN_141b60c30(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cf6f20

// @f4 0x141cf6f90
namespace f4m_141cf6f90 {
struct BSTEventSinkBSProceduralGeomEvent;  // BSTEventSink<BSProceduralGeomEvent>

// BSTArray<BSTEventSink<BSProceduralGeomEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSProceduralGeomEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSProceduralGeomEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cf6f90

// @f4 0x141cf6fc0
namespace f4m_141cf6fc0 {
extern "C" void FUN_141b60b70(void* self, uint32_t arg, uint32_t size);

// The jobber singleton object, the pointer published for it, and its virtual table.  src: RTTI (class key)
extern "C" uint8_t DAT_14609bd60[];
extern "C" void* DAT_14609bd58;
extern "C" uint8_t DAT_142e33a60[];

// Constructs the singleton in its static storage and publishes it.  src: reasoned name
void* Jobber_Init()
{
    FUN_141b60b70(DAT_14609bd60, 0, 0x20);
    DAT_14609bd58 = DAT_14609bd60;
    *(void**)DAT_14609bd60 = DAT_142e33a60;
    return DAT_14609bd60;
}
}   // namespace f4m_141cf6fc0
