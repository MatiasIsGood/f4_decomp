// src/f4staging/f4blk_140210000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <xutility>
#include <new>
#include "BSTArray.h"

// @f4 0x14021b0a0
namespace f4m_14021b0a0 {
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" bool FUN_1403151f0(void* self, int a);
extern "C" void FUN_1403fe6d0(void* self, void* a, int b);

struct Cls_14021b0a0 {
    uint8_t unk00[0xe0];
    uint8_t* unk_e0;
};

struct RefCounted_14021b0a0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int FUN_14021b0a0(void** self, void* a)
{
    void* result = nullptr;
    FUN_14000ab60(a, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        uint8_t* inner = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(ptr) + 0xe0);
        if (inner[0x1a] == 0x2a) {
            if (FUN_1403151f0(inner, 0)) {
                void* v = *self;
                FUN_1403fe6d0(ptr, *reinterpret_cast<void**>(v), 0);
            }
        }
        RefCounted_14021b0a0* rc = reinterpret_cast<RefCounted_14021b0a0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_14021b0a0

// @f4 0x14021b150
namespace f4m_14021b150 {
// src: modding community (scene object name and reference count)
struct NiAVObject {
    const void* vtable;
    uint32_t refCount;
    const char* name;
};

// src: modding community (form layout and actor reference type)
struct TESForm {
    const void* vtable;
    const void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

enum { kActorReference = 0x41 };

// src: reasoned names for the scene traversal context and its two totals
struct SceneTotals {
    const void** filter;
    uint32_t* roundedTotal;
    uint32_t* countTotal;
};

struct SceneMeasurements {
    float* amount;
    uint32_t* count;
};

const char* FUN_141b41fe0(const char* const* name);
TESForm* FUN_140408580(NiAVObject* object);
bool FUN_1401f4960(const void* filter, TESForm* form);
void FUN_14022b0f0(NiAVObject* object, SceneMeasurements* measurements);

extern const float DAT_142c48d60;

// src: reasoned name from the filtering and accumulation of scene measurements
uint32_t AccumulateSceneObjectMeasurements(SceneTotals* totals, NiAVObject* object) {
    if (!object || _stricmp(FUN_141b41fe0(&object->name), "ActorNode") == 0) {
        return 0;
    }

    TESForm* form = FUN_140408580(object);
    if (!form || !FUN_1401f4960(*totals->filter, form)) {
        return 0;
    }
    TESForm* actor = form->formType == kActorReference ? form : nullptr;
    if (actor) {
        return 0;
    }

    float amount;
    uint32_t count = 0;
    amount = 0.0f;
    SceneMeasurements measurements = {&amount, &count};
    FUN_14022b0f0(object, &measurements);

    float rounded = static_cast<float>(static_cast<int32_t>(amount));
    if (!(rounded - amount >= 0.0f)) {
        rounded += DAT_142c48d60;
    }
    float nonnegative = 0.0f;
    if (rounded >= 0.0f) {
        nonnegative = rounded;
    }
    *totals->roundedTotal += static_cast<uint32_t>(nonnegative);
    *totals->countTotal += count;
    return 0;
}
}   // namespace f4m_14021b150

// @f4 0x14021b3e0
namespace f4m_14021b3e0 {
extern uint32_t DAT_1438cce04;

struct TESForm {
    uint8_t pad00[0x14];
    uint32_t formID;
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

struct TESObjectREFR {
    uint8_t pad00[0x20];
    BSHandleRefObject handleRef;
    uint8_t pad30[0xb0];
    TESForm* baseObject;
};

template <class T>
struct NiPointerHolder {
    T* ptr;
};

extern bool FUN_14000ab60(uint32_t& handle, TESObjectREFR*& outRef);

struct RefCountFunctor {
    TESForm* targetForm;
    uint32_t* countOut;

    uint32_t FUN_14021b3e0(uint32_t& handle) const;
};

uint32_t RefCountFunctor::FUN_14021b3e0(uint32_t& handle) const {
    if (handle != DAT_1438cce04) {
        TESObjectREFR* resolvedRef = nullptr;
        FUN_14000ab60(handle, resolvedRef);
        NiPointerHolder<TESObjectREFR> refHolder = { resolvedRef };
        if (refHolder.ptr) {
            if (refHolder.ptr->baseObject->formID == targetForm->formID) {
                ++(*countOut);
            }
            refHolder.ptr->handleRef.DecRefCount();
        }
    }
    return 1;
}
}   // namespace f4m_14021b3e0

// @f4 0x14021b470
namespace f4m_14021b470 {
extern "C" {
    struct FUN_14021b470_VTable {
        uint8_t unk00[0x168];
        void (*func_168)(void* param_r8, void* param_rdx);
    };

    struct FUN_14021b470_Base {
        void* ptr_to_vtable;
    };
}

int32_t FUN_14021b470(FUN_14021b470_Base* self, void* param_rdx)
{
    FUN_14021b470_VTable* vtable = *(FUN_14021b470_VTable**)param_rdx;
    void* r8 = param_rdx;
    
    void* rdx_val = *(void**)self;
    void* rdx_deref = *(void**)rdx_val;

    vtable->func_168(r8, rdx_deref);

    return 0;
}
}   // namespace f4m_14021b470

// @f4 0x14021b570
namespace f4m_14021b570 {
// Nothing names this function: it reads no data and no string, it has no symbol
// of its own, and neither has the routine it hands the work to, so it keeps its
// address.
//
// It answers whether the thing it was given is there.  When it is, the routine
// that works on it is given the object this function came with, the thing itself,
// and the byte this function came with; when it is not, nothing is done.  Only
// the presence is reported - whatever the routine returns is not used, and the
// answer stays true whether or not the routine did anything with it.
//
// The object is only handed along and is never looked at here, so nothing is
// claimed about what it is.  The byte is likewise only handed along; the routine
// it reaches simply tests it for zero, so a flag is all that is known of it.
extern void FUN_1403f7180(void* context, void* target, unsigned char flag);

bool FUN_14021b570(void* context, unsigned char flag, void* target)
{
    bool present = (target != 0);
    if (present)
    {
        FUN_1403f7180(context, target, flag);
    }
    return present;
}
}   // namespace f4m_14021b570

// @f4 0x14021b5b0
namespace f4m_14021b5b0 {
struct Arg1;
struct Result0;
struct Local18;
struct Object;
struct Result1;
struct Type5_0;

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

struct Result0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Local18
{
	char pad00[0x8];
};

struct Object
{
	Type5_0* p0;
};

struct Result1
{
	unsigned int u0;
};

struct Type5_0
{
	unsigned int u0;
};

extern unsigned __int64 DAT_1459dd7b8;
Result0* FUN_140152c90(unsigned int);
Result1* FUN_140411410(Result0*, void*);

unsigned int FUN_14021b5b0(Object* apThis, Arg1* apArg1)
{
	Local18 kLocal18;
	unsigned __int64 v0 = DAT_1459dd7b8;
	if (v0)
	{
	if (apArg1->u0 == v0)
	{
	Result0* r0 = FUN_140152c90(apArg1->u8);
	if (r0)
	{
	if (r0->u1a == 0x40)
	{
	Result1* r1 = FUN_140411410(r0, &kLocal18);
	unsigned int v1 = r1->u0;
	apThis->p0->u0 = v1;
	}
	}
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_14021b5b0

// @f4 0x14021b620
namespace f4m_14021b620 {
// src: PC_PDB_2019 0x14021b620

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace PowerUtils
{
    class PowerGrid
    {
    public:
        ~PowerGrid();
        static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
        unsigned int QSize() const { return uiCapacity - uiFree; }

        unsigned __int64 unk00;
        unsigned int unk08;
        volatile unsigned int uiCapacity;
        unsigned int uiFree;
    };
}

struct FUN_14021b620_Lambda
{
    BSContainer::ForEachResult FUN_14021b620(PowerUtils::PowerGrid*& arGrid, bool& abRemove) const;
};

BSContainer::ForEachResult FUN_14021b620_Lambda::FUN_14021b620(PowerUtils::PowerGrid*& arGrid, bool& abRemove) const
{
    abRemove = arGrid->QSize() == 0;
    if (abRemove)
        delete arGrid;
    return BSContainer::kContinue;
}
}   // namespace f4m_14021b620

// @f4 0x14021b6a0
namespace f4m_14021b6a0 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
void FUN_14023a900(__int64, __int64, unsigned char);
void FUN_141b0f2e0(__int64, __int64, unsigned int);
void FUN_141b0f450(__int64, __int64) throw();
static __forceinline void Help_1(__int64& v1037, __int64 v1005, __int64 v1035, unsigned int v1036)
{
    v1037 = (__int64)(v1005);
    FUN_141b0f2e0((__int64)(v1035), (__int64)(v1037), (int)((int)(v1036)));
}

static __forceinline void Help_2(unsigned int& v1003, __int64 v1002, unsigned char& v1004)
{
    v1003 = (unsigned int)(*(int*)((char*)(v1002) + 12));
    v1004 = (bool)(v1003 == (unsigned int)*(int*)((char*)(v1002) + 16));
}

int FUN_14021b6a0(__int64 a0, __int64 a1)
{
    int ret_p2;
    __int64 v1002;
    unsigned int v1003;
    
    __int64 v1005;
    __int64 v1006;
    __int64 v1020;
    __int64 v1021;
    __int64 v1035;
    unsigned int v1036;
    __int64 v1037;
    unsigned int v1051;
    unsigned char v1004;
    {
    unsigned int v1053;
    v1002 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    {
          unsigned int& v1003_in1 = v1003;
          __int64 v1002_in1 = v1002;
          unsigned char& v1004_in1 = v1004;
          v1003_in1 = (unsigned int)(*(int*)((char*)(v1002_in1) + 12));
          v1004_in1 = (bool)(v1003_in1 == (unsigned int)*(int*)((char*)(v1002_in1) + 16));
      }
    *(unsigned char*)((char*)((__int64)(a1))) = (unsigned char)(v1004);
    if (v1004 != (unsigned char)0) {
        v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
        if (v1005 != (__int64)0) {
            v1006 = (__int64)(v1005);
            FUN_14023a900((__int64)(v1006), (__int64)((__int64)(a1)), (unsigned char)(v1004));
            if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                v1020 = (__int64)((__int64)DAT_1438cce00);
                v1021 = (__int64)((__int64)DAT_1438cc980);
                FUN_141b0f450((__int64)(v1021), (__int64)(v1020));
            }
            v1035 = (__int64)((__int64)DAT_1438cc980);
            v1036 = (unsigned int)((unsigned int)0);
            v1037 = (__int64)(v1005);
            FUN_141b0f2e0((__int64)(v1035), (__int64)(v1037), (int)((int)(v1036)));
        }
        v1051 = (unsigned int)((int)1);
        { ret_p2 = (int)((int)(v1051)); goto exit_p2; }
    }
    v1053 = (unsigned int)((int)1);
    ret_p2 = (int)((unsigned int)(v1053));
    }
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_14021b6a0

// @f4 0x14021b750
namespace f4m_14021b750 {
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" void* FUN_14006b1f0();
extern "C" void* FUN_1401f7950(void* a, void* b);
extern "C" bool FUN_140201930(void* a, void* b);
extern "C" uint32_t DAT_1438cce04;

struct Cls_14021b750 {
    void* unk00;
    void* unk08;
    void** unk10;
};

struct Other_14021b750 {
    uint32_t unk00;
};

struct RefCounted_14021b750 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" uint32_t FUN_14021b750(Cls_14021b750* self, Other_14021b750* other)
{
    uint32_t result = 0;
    uint32_t key = DAT_1438cce04;
    if (other->unk00 != key) {
        void* ptr = nullptr;
        FUN_14000ab60(other, &ptr);
        void* rbx = ptr;
        if (rbx != nullptr) {
            void* rax = FUN_14006b1f0();
            void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(rbx) + 0x58);
            float f = reinterpret_cast<float(*)(uint8_t*, void*)>(vtbl[3])(reinterpret_cast<uint8_t*>(rbx) + 0x58, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x348));
            if (f > 0.0f) {
                void* r = FUN_1401f7950(self->unk00, rbx);
                if (r == nullptr) {
                    if (FUN_140201930(rbx, self->unk08)) {
                        *self->unk10 = rbx;
                    }
                }
            }
            RefCounted_14021b750* rc = reinterpret_cast<RefCounted_14021b750*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if ((val & 0x3ff) == 0) {
                void** vtbl2 = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
            }
        }
    }
    void* p = *self->unk10;
    result = (p == nullptr) ? 1U : 0U;
    return result;
}
}   // namespace f4m_14021b750

// @f4 0x14021b820
namespace f4m_14021b820 {
extern unsigned char g_142c48d60[];
void FUN_140408850(__int64, __int64);
__int64 FUN_14040f290(__int64);

void FUN_14021b820(__int64 a0, __int64 a1)
{
    struct { __int64 q[10]; } lframe;
    __int64 v1010;
    __int64 v1019;
    __int64 v1024;
    unsigned int v1033;
    __int64 v1034;
    __int64 v1035;
    unsigned int v1036;
    __int64 v1037;
    unsigned int v1038;
    int v_lh3;
    unsigned int v1039;
    unsigned int v1040;
    int v_lh1;
    __int64 v1041;
    int v_lh2;
    __int64 v1042;
    __int64 v1047;
    __int64 v1056;
    unsigned int v1057;
    __int64 v1058;
    __int64 v1059;
    __int64 v1064;
    __int64 v1073;
    unsigned int v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1081;
    __int64 v1090;
    unsigned int v1091;
    __int64 v1092;
    __int64 v1093;
    __int64 v1098;
    __int64 v1107;
    __int64 v1108;
    float v1109;
    __int64 v1123;
    __int64 v1124;
    unsigned int v1125;
    __int64 v1126;
    __int64 v1131;
    if ((__int64)*(__int64*)((char*)((__int64)(a1)) + 224) != (__int64)0) {
        if ((__int64)*(__int64*)((char*)((__int64)(a1)) + 184) != (__int64)0) {
            v1010 = (__int64)FUN_14040f290((__int64)(a1));
            if (v1010 != (__int64)0) {
                v1019 = (__int64)(a1);
                v1024 = (__int64)FUN_14040f290((__int64)(v1019));
                v1033 = (unsigned int)(*(int*)((char*)(v1024) + 20));
            } else {
                v1033 = (unsigned int)((unsigned int)0);
            }
            v1034 = (__int64)(*(__int64*)((char*)(a1) + 184));
            *(int*)((char*)((__int64)&lframe)) = (int)(v1033);
            v1035 = (__int64)((__int64)&v_lh1);
            v1036 = (unsigned int)(*(int*)((char*)(v1034) + 20));
            v1037 = (__int64)(*(__int64*)((char*)(a1) + 224));
            v1038 = (unsigned int)((int)4);
            v_lh3 = (int)(v1036);
            v1039 = (unsigned int)(*(int*)((char*)(v1037) + 20));
            v1040 = (unsigned int)(*(int*)((char*)(a1) + 20));
            v_lh1 = (int)(v1040);
            v1041 = (__int64)(*(__int64*)((char*)(a0)));
            v_lh2 = (int)(v1039);
            v1042 = (__int64)(a0);
            v1047 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1041) + 48)))((__int64)(v1042), (__int64)(v1035), (int)((int)(v1038)));
            v1056 = (__int64)((__int64)&v_lh2);
            v1057 = (unsigned int)((int)4);
            *(__int64*)((char*)(a0) + 8) += v1047;
            *(__int64*)((char*)(a0) + 368) = (__int64)(v1047);
            v1058 = (__int64)(*(__int64*)((char*)(a0)));
            v1059 = (__int64)(a0);
            v1064 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1058) + 48)))((__int64)(v1059), (__int64)(v1056), (int)((int)(v1057)));
            v1073 = (__int64)((__int64)&v_lh3);
            v1074 = (unsigned int)((int)4);
            *(__int64*)((char*)(a0) + 8) += v1064;
            *(__int64*)((char*)(a0) + 368) = (__int64)(v1064);
            v1075 = (__int64)(*(__int64*)((char*)(a0)));
            v1076 = (__int64)(a0);
            v1081 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1075) + 48)))((__int64)(v1076), (__int64)(v1073), (int)((int)(v1074)));
            v1090 = (__int64)((__int64)&lframe);
            v1091 = (unsigned int)((int)4);
            *(__int64*)((char*)(a0) + 8) += v1081;
            *(__int64*)((char*)(a0) + 368) = (__int64)(v1081);
            v1092 = (__int64)(*(__int64*)((char*)(a0)));
            v1093 = (__int64)(a0);
            v1098 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1092) + 48)))((__int64)(v1093), (__int64)(v1090), (int)((int)(v1091)));
            v1107 = (__int64)((__int64)&lframe + (__int64)16);
            v1108 = (__int64)(a1);
            v1109 = (float)((float)(*(float*)g_142c48d60));
            *(float*)((char*)((__int64)&lframe) + 76) = (float)(v1109);
            *(__int64*)((char*)(a0) + 8) += v1098;
            *(__int64*)((char*)(a0) + 368) = (__int64)(v1098);
            FUN_140408850((__int64)(v1108), (__int64)(v1107));
            v1123 = (__int64)(*(__int64*)((char*)(a0)));
            v1124 = (__int64)((__int64)&lframe + (__int64)16);
            v1125 = (unsigned int)((int)64);
            v1126 = (__int64)(a0);
            v1131 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1123) + 48)))((__int64)(v1126), (__int64)(v1124), (int)((int)(v1125)));
            *(__int64*)((char*)(a0) + 8) += v1131;
        }
    }
    return;
}
}   // namespace f4m_14021b820

// @f4 0x14021b970
namespace f4m_14021b970 {
class DispatchInterface14021b970_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface14021b970_3e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface14021b970_5b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface14021b970_7a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface14021b970_99 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_14021b970(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14021b970_21*>(arg1)->Invoke(arg2, 4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x8) + callResult1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x170) = callResult1;
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface14021b970_3e*>(arg1)->Invoke(arg3, 4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x8) + callResult2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x170) = callResult2;
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface14021b970_5b*>(arg1)->Invoke(arg4, 4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x8) + callResult3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x170) = callResult3;
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface14021b970_7a*>(arg1)->Invoke(arg5, 4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x8) + callResult4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x170) = callResult4;
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface14021b970_99*>(arg1)->Invoke(arg6, 0x40);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x8) + callResult5);
    return callResult5;
}
}   // namespace f4m_14021b970

// @f4 0x14021ba50
namespace f4m_14021ba50 {
struct MemoryManager;
struct GridNode;
struct ForEachFunctionImpl;
struct ForEachFunctionTable;
extern const ForEachFunctionTable DAT_142c669c8;
extern void (*DAT_142c17848)(void);

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ForEachFunctionTable
{
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*DeleteThis)(ForEachFunctionImpl* impl, bool freeMemory);
};

struct ForEachFunctionImpl
{
    const ForEachFunctionTable* table;
    void* capturedFirst;
    void* capturedSecond;
};

struct ForEachFunction
{
    void* inlineStorage0;
    void* inlineStorage1;
    void* inlineStorage2;
    ForEachFunctionImpl* impl;
};

struct ForEachVisitor
{
    ForEachFunction* function;
};

void FUN_140224e50(void* list, ForEachVisitor* visitor);

struct VisitContext
{
    void* first;
    void* second;
    int32_t* visitedCount;
};

struct GridNode
{
    void* unk00;
    uint8_t list[1];
};

inline void* AllocateImpl(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// src: PC_PDB_2019 0x14021ba50
int32_t FUN_14021ba50(VisitContext* context, GridNode* node)
{
    if (node)
    {
        ForEachVisitor visitor;
        ForEachFunction function;
        void* first = context->first;
        void* second = context->second;
        void* memory = AllocateImpl(0x20);
        if (!memory)
        {
            DAT_142c17848();
            __assume(0);
        }
        ForEachFunctionImpl* impl = static_cast<ForEachFunctionImpl*>(memory);
        impl->table = &DAT_142c669c8;
        (&impl->capturedFirst)[0] = first;
        impl->capturedSecond = second;
        function.impl = impl;
        visitor.function = &function;
        FUN_140224e50(node->list, &visitor);
        if (function.impl)
        {
            function.impl->table->DeleteThis(function.impl, function.impl != (ForEachFunctionImpl*)&function);
        }
        ++*context->visitedCount;
    }
    return 1;
}
}   // namespace f4m_14021ba50

// @f4 0x14021bb50
namespace f4m_14021bb50 {
struct HandleBase {
  virtual ~HandleBase();
  virtual void DeleteThis();
  volatile long refs;
  void Release() {
    if (!(_InterlockedDecrement(&refs) & 1023))
      DeleteThis();
  }
};
class ActorValueInfo;
struct ActorValueOwner {
  virtual ~ActorValueOwner();
  virtual float GetValue(const ActorValueInfo &) const;
  virtual float GetPermanentValue(const ActorValueInfo &) const;
  virtual float GetBaseValue(const ActorValueInfo &) const;
};
class ActorValue {
public:
  char actorValues[0x340];
  ActorValueInfo *powerGenerated, *powerRadiation;
};
extern ActorValue &FUN_14006b1f0();
class TESObjectREFR {
public:
  char objectData[0x20];
  HandleBase handle;
  char formData[0x28];
  ActorValueOwner values;
  float GetPower(ActorValueInfo *ActorValue::*member) {
    ActorValueInfo *info = FUN_14006b1f0().*member;
    return values.GetBaseValue(*info);
  }
};
extern bool FUN_14000ab60(unsigned &, TESObjectREFR *&);
extern bool FUN_1402011b0(const TESObjectREFR &);
extern bool FUN_1401fc140(const TESObjectREFR &);
struct ItemArena {
  void *allocator;
  typedef TESObjectREFR *Value;
  struct Page {
    Value entries[32];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  Value *endPos;
  Value *beginPos;
  unsigned size;
  struct Iterator {
    Value *value;
    Page *page;
    Iterator(Value *value, Page *page) : value(value), page(page) {}
    void advance() {
      if (++value >= page->entries + 32) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    Value *current = endPos;
    if (tail && current >= tail->entries + 32 && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};
extern ItemArena::Value *FUN_14024b470(ItemArena *);
struct CollectPowerItems {
  const ItemArena &visited;
  ItemArena &powerItems;
  unsigned operator()(unsigned &arhItem) const;
};
// src: PC_PDB_2019 0x14021bb50
unsigned CollectPowerItems::operator()(unsigned &arhItem) const {
  TESObjectREFR *resolved = 0;
  FUN_14000ab60(arhItem, resolved);
  TESObjectREFR *spitem = resolved;
  if (spitem) {
    const ItemArena &seen = visited;
    unsigned index = 0, found = ~0u;
    ItemArena::Iterator it = seen.begin(), end = seen.end();
    for (; it.value != end.value; ++index, it.advance()) {
      if (*it.value == spitem) {
        found = index;
        break;
      }
    }
    bool absent = found == ~0u;
    if (absent && (spitem->GetPower(&ActorValue::powerGenerated) > 0 ||
                   spitem->GetPower(&ActorValue::powerRadiation) > 0 ||
                   FUN_1402011b0(*spitem) || FUN_1401fc140(*spitem))) {
      ItemArena &items = powerItems;
      unsigned index = 0, found = ~0u;
      ItemArena::Iterator it = items.begin(), end = items.end();
      for (; it.value != end.value; ++index, it.advance()) {
        if (*it.value == spitem) {
          found = index;
          break;
        }
      }
      if (found == ~0u) {
        TESObjectREFR **slot = FUN_14024b470(&items);
        if (slot)
          *slot = spitem;
      }
    }
    spitem->handle.Release();
  }
  return 1;
}
}   // namespace f4m_14021bb50

// @f4 0x14021bde0
namespace f4m_14021bde0 {
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase();
};
namespace PowerUtils {
struct GridConnection {
  unsigned uiConnection, uiConnector;
};
struct GridSaveLoadData {
  unsigned uiNode;
  GridConnection kConnection;
};
} // namespace PowerUtils
class ChunkQueue_140239720 : private BSTObjectArenaScrapAllocBase {
public:
  typedef PowerUtils::GridSaveLoadData Value;
  struct Page {
    Value entries[32];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  Value *endPos;
  Value *beginPos;
  unsigned size;
  ~ChunkQueue_140239720();
  ChunkQueue_140239720()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  struct Iterator {
    Value *value;
    Page *page;
    Iterator(Value *value, Page *page) : value(value), page(page) {}
    Iterator(const Iterator &other) : value(other.value), page(other.page) {}
    void advance() {
      if (++value >= page->entries + 32) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    Value *current = endPos;
    if (tail && current >= tail->entries + 32 && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};

struct EdgeCollector;
struct CollectorMethods {
  void *invokeMethods[4];
  void (*dispose)(EdgeCollector *, bool);
};
extern const CollectorMethods DAT_142c668c8;
struct EdgeCollector {
  const CollectorMethods *methods;
  ChunkQueue_140239720 *edges;
};
struct CollectEdges {
  EdgeCollector storage;
  void *allocator;
  EdgeCollector *active;
  explicit CollectEdges(ChunkQueue_140239720 &edges) {
    storage.methods = &DAT_142c668c8;
    storage.edges = &edges;
    active = &storage;
  }
  ~CollectEdges() {
    if (active)
      active->methods->dispose(active, active != &storage);
  }
};
struct GridAdjacencyMap {
  void *allocator;
  char table[40];
};
extern void FUN_140224e50(const void *, CollectEdges *const &);

class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual void Seek();
  virtual void GetPosition();
  virtual void GetSize();
  virtual void Read();
  virtual void Flush();
  virtual size_t DoWrite(const void *, size_t) = 0;
  size_t m_uiAbsoluteCurrentPos;
  size_t WriteRaw(const void *data, size_t bytes) {
    size_t written = DoWrite(data, bytes);
    m_uiAbsoluteCurrentPos += written;
    return written;
  }
};
class BSFile : public NiBinaryStream {
public:
  unsigned char streamData[0x160];
  size_t uiResult;
  void WriteSize(unsigned count) { Write(count); }
  __forceinline void Write(const unsigned &value) {
    uiResult = WriteRaw(&value, sizeof(value));
  }
};
extern const char DAT_142c66650[], DAT_142c66688[];
class ConsoleLog {
public:
  void PrintLine(const char *, ...);
};
extern ConsoleLog *DAT_1458e0ae0;
namespace PowerUtils {
class PowerGrid {
public:
  GridAdjacencyMap AdjacencyMap;
};
} // namespace PowerUtils
struct lambda_94b787967fe2d7d204d47a634238ce1f {
  BSFile &stream;
  int operator()(PowerUtils::PowerGrid *apGrid) const
      throw(); // Q14: export has no exception frame
};

// src: PC_PDB_2019 0x14021bde0
int lambda_94b787967fe2d7d204d47a634238ce1f::operator()(
    PowerUtils::PowerGrid *apGrid) const throw() {
  if (apGrid) {
    ChunkQueue_140239720 edgesA;
    {
      CollectEdges collect(edgesA);
      FUN_140224e50(apGrid->AdjacencyMap.table, &collect);
    }
    stream.WriteSize(edgesA.size);
    ChunkQueue_140239720::Iterator it = edgesA.begin();
    ChunkQueue_140239720::Iterator end = edgesA.end();
    for (; it.value != end.value; it.advance()) {
      BSFile &output = stream;
      const PowerUtils::GridSaveLoadData &edge = *it.value;
      output.Write(edge.uiNode);
      output.Write(edge.kConnection.uiConnection);
      output.Write(edge.kConnection.uiConnector);
      if (edge.kConnection.uiConnector)
        DAT_1458e0ae0->PrintLine(DAT_142c66650, edge.uiNode,
                                 edge.kConnection.uiConnection,
                                 edge.kConnection.uiConnector);
      else
        DAT_1458e0ae0->PrintLine(DAT_142c66688, edge.uiNode,
                                 edge.kConnection.uiConnection);
    }
  }
  return 1;
}
}   // namespace f4m_14021bde0
