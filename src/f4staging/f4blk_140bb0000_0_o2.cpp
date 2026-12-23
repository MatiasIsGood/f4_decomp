// src/f4staging/f4blk_140bb0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140bb0180
namespace f4m_140bb0180 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    struct ObjectInterface {
        bool SetMember(void* obj, const char* name, const Value& value, bool flag);
        bool PushBack(void* obj, const Value& value);
        void ObjectRelease(Value* value, void* p);
    };

    ObjectInterface* pInterface;  // +0x00
    unsigned int Flags;           // +0x08
    void* pObject;                // +0x10
    void* tail;                   // +0x18

    Value() : pInterface(0), Flags(0) {}
    Value(const char* text) : pInterface(0), Flags(6), pObject((void*)text) {}
};

} // namespace GFx
} // namespace Scaleform

class BGSKeyword {
    unsigned char pad[0x1a];
public:
    unsigned char formType;  // +0x1a
    const char* GetDisplayName() const;
};

struct GFxState {
    unsigned char pad[0x40];
    void* pfn;
};

extern "C" void FUN_1420ff480(void* self, void* value, void* a3, void* a4, int a5);

// The menu's keyword callback: captures the array to fill and the movie state.
struct RobotModFunctor {
    Scaleform::GFx::Value* pArray;   // +0x00
    void* pState;                    // +0x08

    int operator()(BGSKeyword* apObj);
};

// src: PC_PDB_2019 0x140bb0180
int RobotModFunctor::operator()(BGSKeyword* apObj)
{
    if (apObj->formType == 4 && (pArray->Flags & 0x8f) == 9)
    {
    Scaleform::GFx::Value tmpObj;
    FUN_1420ff480(((GFxState*)pState)->pfn, &tmpObj, 0, 0, 0);

    Scaleform::GFx::Value arg(apObj->GetDisplayName());
    tmpObj.pInterface->SetMember(tmpObj.pObject, "text", arg, (tmpObj.Flags & 0x8f) == 0xa);
    if (((uint8_t)(arg.Flags >> 6) & 1) != 0)
        ((Scaleform::GFx::Value::ObjectInterface*)arg.pInterface)->ObjectRelease(&arg, arg.pObject);

    pArray->pInterface->PushBack(pArray->pObject, tmpObj);
    if (((uint8_t)(tmpObj.Flags >> 6) & 1) != 0)
        ((Scaleform::GFx::Value::ObjectInterface*)tmpObj.pInterface)->ObjectRelease(&tmpObj, tmpObj.pObject);

    }
    return 1;
}
}   // namespace f4m_140bb0180

// @f4 0x140bb02a0
namespace f4m_140bb02a0 {
uint8_t FUN_141270710(char*, char*);
void FUN_1412704b0(char*, char*);
extern char* DAT_145a5fc90;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140bb02a0(char* arg0, char* arg1)
{
    char* value1 = DAT_145a5fc90;
    char* value2 = *reinterpret_cast<char**>(arg1);
    uint8_t result3 = FUN_141270710(value1, value2);
    if (result3 == 0) {
        char* value4 = *reinterpret_cast<char**>(arg1);
        char* value5 = DAT_145a5fc90;
        FUN_1412704b0(value5, value4);
    }
    return 1;
}
}   // namespace f4m_140bb02a0

// @f4 0x140bb02e0
namespace f4m_140bb02e0 {
uint8_t FUN_141270710(char*, char*);
void FUN_1412704b0(char*, char*);
extern char* DAT_145a5fc90;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140bb02e0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = DAT_145a5fc90;
    uint8_t result3 = FUN_141270710(value2, value1);
    if (result3 == 0) {
        char* value4 = DAT_145a5fc90;
        FUN_1412704b0(value4, value1);
    }
    return 1;
}
}   // namespace f4m_140bb02e0

// @f4 0x140bb0340
namespace f4m_140bb0340 {
char* FUN_1402e8480(char*);
void FUN_140b29a20(char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140bb0340(char* arg0, char* arg1, uint8_t arg2)
{
    char* result1 = FUN_1402e8480(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    FUN_140b29a20(value2, result1, arg1, arg2);
    return 1;
}
}   // namespace f4m_140bb0340

// @f4 0x140bb03a0
namespace f4m_140bb03a0 {
void FUN_140bec360(char*, char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140bb03a0(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = *reinterpret_cast<char**>(arg1);
    FUN_140bec360(value2, value3, value1);
    return 1;
}
}   // namespace f4m_140bb03a0

// @f4 0x140bb03e0
namespace f4m_140bb03e0 {
struct Target;
void FUN_140beb060(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140bb03e0(Target** slot)
{
    FUN_140beb060(*slot);
    return 1;
}
}   // namespace f4m_140bb03e0

// @f4 0x140bb0420
namespace f4m_140bb0420 {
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
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual unsigned char s69(__int64);
};

__int64 FUN_140568f60(__int64);
void FUN_1420b9c80(__int64, __int64, __int64);
void FUN_1420c2970(__int64, __int64, __int64);
void FUN_1420d05e0(__int64, __int64, __int64, __int64, unsigned char);
void FUN_1420ff480(__int64, __int64, int, int, int);

int FUN_140bb0420(__int64 a0, __int64 a1)
{
    struct { __int64 q[3]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    unsigned int v1012;
    unsigned int v1013;
    __int64 v1027;
    unsigned int v1028;
    __int64 v1029;
    __int64 v1030;
    unsigned int v1031;
    __int64 v1032;
    __int64 v1033;
    unsigned char v1034;
    unsigned int v1048;
    unsigned int v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    __int64 v1066;
    __int64 v1071;
    __int64 v1080;
    unsigned int v1081;
    __int64 v1082;
    __int64 v1083;
    unsigned int v1084;
    __int64 v1085;
    __int64 v1086;
    unsigned char v1087;
    unsigned int v1101;
    unsigned int v1102;
    __int64 v1103;
    __int64 v1104;
    __int64 v1105;
    __int64 v1119;
    __int64 v1120;
    __int64 v1121;
    unsigned char v1126;
    unsigned char v1135;
    __int64 v1136;
    __int64 v1137;
    unsigned int v1138;
    unsigned int v1139;
    __int64 v1140;
    unsigned int v1141;
    __int64 v1142;
    __int64 v1143;
    unsigned int v1144;
    unsigned char v1145;
    unsigned int v1159;
    unsigned int v1160;
    __int64 v1161;
    __int64 v1162;
    __int64 v1163;
    __int64 v1177;
    __int64 v1178;
    __int64 v1179;
    __int64 v1180;
    unsigned int v1197;
    unsigned char t12;
    unsigned char t24;
    unsigned char t38;
    v1006 = (__int64)((__int64)(a0));
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1008 = (__int64)((__int64)(a1));
    v1009 = (__int64)(*(__int64*)((char*)(v1007) + 64));
    v1010 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    v1011 = (unsigned int)((unsigned int)0);
    v1012 = (unsigned int)((unsigned int)0);
    v1013 = (unsigned int)((unsigned int)0);
    FUN_1420ff480((__int64)(v1009), (__int64)(v1010), (int)((int)(v1013)), (int)((int)(v1012)), (int)((int)(v1011)));
    v1027 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1011);
    *(int*)((char*)((__int64)&lframe) + 8) = (int)((int)2);
    *(unsigned char*)((char*)((__int64)&lframe) + 16) = (unsigned char)((unsigned char)1);
    v1028 = (unsigned int)(*(int*)((char*)(v1027) + 8));
    v1029 = (__int64)(*(__int64*)((char*)(v1027) + 16));
    v1030 = (__int64)(*(__int64*)((char*)(v1027)));
    v1031 = (unsigned int)(v1028 & (unsigned int)143);
    v1032 = (__int64)((__int64)&lframe);
    v1033 = (__int64)(const char*)"enabled";
    v1034 = (unsigned char)(v1031 == (unsigned int)10);
    FUN_1420d05e0((__int64)(v1030), (__int64)(v1029), (__int64)(v1033), (__int64)(v1032), (unsigned char)(v1034));
    v1048 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 8));
    v1049 = (unsigned int)(v1048 >> (unsigned char)6);
    t12 = (unsigned char)((unsigned char)(v1049) & (unsigned char)1);
    if (t12 != (unsigned char)0) {
        v1050 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 16));
        v1051 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1052 = (__int64)((__int64)&lframe);
        FUN_1420b9c80((__int64)(v1051), (__int64)(v1052), (__int64)(v1050));
    }
    v1066 = (__int64)(v1008);
    v1071 = (__int64)FUN_140568f60((__int64)(v1066));
    v1080 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1011);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1071);
    *(int*)((char*)((__int64)&lframe) + 8) = (int)((int)6);
    v1081 = (unsigned int)(*(int*)((char*)(v1080) + 8));
    v1082 = (__int64)(*(__int64*)((char*)(v1080) + 16));
    v1083 = (__int64)(*(__int64*)((char*)(v1080)));
    v1084 = (unsigned int)(v1081 & (unsigned int)143);
    v1085 = (__int64)((__int64)&lframe);
    v1086 = (__int64)(const char*)"text";
    v1087 = (unsigned char)(v1084 == (unsigned int)10);
    FUN_1420d05e0((__int64)(v1083), (__int64)(v1082), (__int64)(v1086), (__int64)(v1085), (unsigned char)(v1087));
    v1101 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 8));
    v1102 = (unsigned int)(v1101 >> (unsigned char)6);
    t24 = (unsigned char)((unsigned char)(v1102) & (unsigned char)1);
    if (t24 != (unsigned char)0) {
        v1103 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 16));
        v1104 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1105 = (__int64)((__int64)&lframe);
        FUN_1420b9c80((__int64)(v1104), (__int64)(v1105), (__int64)(v1103));
    }
    v1119 = (__int64)(*(__int64*)((char*)(v1006)));
    v1120 = (__int64)(v1008);
    v1121 = (__int64)(*(__int64*)((char*)(v1119)));
    v1126 = (unsigned char)((vc0*)(v1119))->s69((__int64)(v1120));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1011);
    *(int*)((char*)((__int64)&lframe) + 8) = (int)((int)3);
    v1135 = (unsigned char)(-v1126);
    v1136 = (__int64)((__int64)&lframe);
    v1137 = (__int64)(const char*)"filterFlag";
    v1138 = (unsigned int)((v1126 != (unsigned char)0) ? (unsigned int)(-1) : (unsigned int)0);
    v1139 = (unsigned int)(v1138 + (unsigned int)2);
    *(int*)((char*)((__int64)&lframe) + 16) = (int)(v1139);
    v1140 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    v1141 = (unsigned int)(*(int*)((char*)(v1140) + 8));
    v1142 = (__int64)(*(__int64*)((char*)(v1140) + 16));
    v1143 = (__int64)(*(__int64*)((char*)(v1140)));
    v1144 = (unsigned int)(v1141 & (unsigned int)143);
    v1145 = (unsigned char)(v1144 == (unsigned int)10);
    FUN_1420d05e0((__int64)(v1143), (__int64)(v1142), (__int64)(v1137), (__int64)(v1136), (unsigned char)(v1145));
    v1159 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 8));
    v1160 = (unsigned int)(v1159 >> (unsigned char)6);
    t38 = (unsigned char)((unsigned char)(v1160) & (unsigned char)1);
    if (t38 != (unsigned char)0) {
        v1161 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 16));
        v1162 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1163 = (__int64)((__int64)&lframe);
        FUN_1420b9c80((__int64)(v1162), (__int64)(v1163), (__int64)(v1161));
    }
    v1177 = (__int64)(*(__int64*)((char*)(v1006) + 16));
    v1178 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    v1179 = (__int64)(*(__int64*)((char*)(v1177) + 16));
    v1180 = (__int64)(*(__int64*)((char*)(v1177)));
    FUN_1420c2970((__int64)(v1180), (__int64)(v1179), (__int64)(v1178));
    v1197 = (unsigned int)((int)1);
    return (int)((int)(v1197));
}
}   // namespace f4m_140bb0420

// @f4 0x140bb0a60
namespace f4m_140bb0a60 {
class TESForm;
class TBO_InstanceData;
class Actor;
class BGSDamageType;

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT : int { ENTRY_POINT_DUMMY = 0x5d };
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};

class ActorValue {
public:
    char pad0[0xa8];
    void* damageType;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

namespace InventoryUserUIUtils {
    unsigned int GetDamageTypePosition(BGSDamageType const*);
}

struct RefCounted {
    virtual void Release(int flags) = 0;
    long refCount;
};

struct Entry {
    unsigned int id;
    float value;
};

struct Group {
    char pad0[8];
    Entry* entries;
    char pad1[8];
    unsigned int count;
};

struct Source {
    void* unk00;
    float* unk08;
    float* unk10;
    Group* groups;
    unsigned int* countPtr;
};

struct Target {
    char pad0[0x20];
    void* damageType;
};

struct State {
    char pad0[8];
    RefCounted* ref;
};

extern "C" {
    extern void* DAT_145aa4388;
    extern float DAT_142c48d60;
}

// src: PC_PDB_2019 0x140bb0a60
int FUN_140bb0a60(Source* source, Target* target, int amount)
{
    State state;
    ((BGSObjectInstance*)&state)->BGSObjectInstance::BGSObjectInstance((TESForm*)target, 0);

    float factor = DAT_142c48d60;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_DUMMY,
                                    (Actor*)DAT_145aa4388, source->unk00,
                                    &state, 0ULL, &factor);

    float value = (float)amount * (*source->unk08) * factor;
    void* compared = target->damageType;
    void* singletonField = ((ActorValue*)&BSTSingletonImplicit<ActorValue>::QInstance())->damageType;
    if (compared == singletonField)
        value += *source->unk10;

    unsigned int damagePos = InventoryUserUIUtils::GetDamageTypePosition((BGSDamageType const*)target);
    Group* groups = source->groups;
    unsigned int groupIndex = *source->countPtr;
    const unsigned int& entryCount = groups[groupIndex].count;
    unsigned int found = 0xffffffff;
    if (entryCount)
    {
        for (unsigned int i = 0; i < entryCount; ++i)
        {
            if (found != 0xffffffff)
                break;
            if (damagePos == groups[groupIndex].entries[i].id)
                found = i;
        }
        if (found != 0xffffffff)
            groups[groupIndex].entries[found].value += value;
    }

    if (state.ref)
    {
        RefCounted* ref = state.ref;
        if (_InterlockedDecrement(&ref->refCount) == 0)
            ref->Release(1);
    }
    return 1;
}
}   // namespace f4m_140bb0a60

// @f4 0x140bb0cd0
namespace f4m_140bb0cd0 {
struct ItemOwner;

struct ItemForm {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    uint32_t flags;

    bool IsSkipped() const { return (flags >> 15) & 1; }

    ItemOwner* FUN_14006fad0();
};

struct ItemEntry {
    float value;
    uint32_t unk04;
    void* unk08;
    ItemForm* form;

    float FUN_14006d1d0();
};

void FUN_140560d00(int entryPoint, void* perkOwner, ...);
uint32_t FUN_140af15e0(ItemOwner* owner);

extern void* DAT_145aa4388;

struct ValuePair {
    uint32_t key;
    float value;
};

struct ValuePairArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct ValueGroup {
    void* unk00;
    ValuePairArray pairs;
};

struct SumValuesFunctor {
    void* unk00;
    void* unk08;
    ValueGroup* groups;
    uint32_t* groupIndex;

    int FUN_140bb0cd0(ItemEntry& entry);
};

int SumValuesFunctor::FUN_140bb0cd0(ItemEntry& entry)
{
    ItemForm* form = entry.form;
    if (form && !form->IsSkipped()) {
        ItemOwner* owner = form->FUN_14006fad0();
        float value = entry.FUN_14006d1d0();
        FUN_140560d00(0x1d, DAT_145aa4388, unk00, unk08, &value);
        if (owner && value > 0.0f) {
            uint32_t key = FUN_140af15e0(owner);
            ValuePairArray& pairs = groups[*groupIndex].pairs;
            uint32_t index = 0xFFFFFFFF;
            for (uint32_t i = 0; i < pairs.size && index == 0xFFFFFFFF; ++i) {
                if (key == static_cast<ValuePair*>(pairs.data)[i].key)
                    index = i;
            }
            if (index != 0xFFFFFFFF)
                static_cast<ValuePair*>(pairs.data)[index].value += value;
        }
    }
    return 1;
}
}   // namespace f4m_140bb0cd0

// @f4 0x140bb0df0
namespace f4m_140bb0df0 {
extern "C" void* FUN_1402e8480(void* self);
extern "C" void FUN_140b29a20(void* self, void* a, void* b, uint8_t c);

extern "C" int FUN_140bb0df0(void** self, void* arg, uint8_t flag)
{
    void* result = FUN_1402e8480(arg);
    FUN_140b29a20(*self, result, arg, flag);
    return 1;
}
}   // namespace f4m_140bb0df0

// @f4 0x140bb0e50
namespace f4m_140bb0e50 {
// src: PC_PDB_2019 0x140bb0e50

class TESForm;

namespace BSContainer {
    enum ForEachResult {
        kContinue = 1,
        kStop = 0
    };
}

typedef struct {
    TESForm* first;
    uint32_t second;
} Tuple_Form_Uint;

typedef struct : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline uint32_t Add(TESForm* aP0, uint32_t aP1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(Tuple_Form_Uint));
        if (index != -1) {
            Tuple_Form_Uint* item = (Tuple_Form_Uint*)data + index;
            if (item) {
                item->first = aP0;
                item->second = aP1;
            }
        }
        return index;
    }
} Array_Form_Uint;

typedef struct {
    Array_Form_Uint& array;

    BSContainer::ForEachResult operator()(TESForm* apForm, uint32_t auiCount) const;
} Lambda_140bb0e50;

BSContainer::ForEachResult Lambda_140bb0e50::operator()(TESForm* apForm, uint32_t auiCount) const
{
    array.Add(apForm, auiCount);
    return BSContainer::kContinue;
}
}   // namespace f4m_140bb0e50
