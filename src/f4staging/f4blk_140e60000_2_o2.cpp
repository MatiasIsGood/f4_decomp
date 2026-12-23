// src/f4staging/f4blk_140e60000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x140e62370
namespace f4m_140e62370 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    __forceinline void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct TESObjectREFR {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[5];
    BSHandleRefObject handleRef;
};

bool FUN_140023740(const uint32_t& handle, TESObjectREFR*& out);


__forceinline TESObjectREFR* LookupRef(uint32_t handle) {
    TESObjectREFR* out = 0;
    FUN_140023740(handle, out);
    return out;
}

struct PackageTarget {
    void FUN_140d09aa0(void* object, void* extra);
};

struct TargetPair {
    void FUN_140e62370(PackageTarget* target);

    uint32_t handle;
    uint32_t unk04;
    void* fallback;
};

// Feeds the referenced object, then the fallback, to the target.
void TargetPair::FUN_140e62370(PackageTarget* target) {
    TESObjectREFR* ref = LookupRef(handle);
    target->FUN_140d09aa0(ref, 0);
    if (ref) {
        ref->handleRef.DecRefHandle();
    }
    target->FUN_140d09aa0(fallback, 0);
}
}   // namespace f4m_140e62370

// @f4 0x140e62400
namespace f4m_140e62400 {
uint64_t FUN_14001de60(uint64_t, uint64_t);
uint64_t FUN_140d06bc0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cec98[];
extern unsigned char DAT_1436cb140[];

uint64_t FUN_140e62400(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    FUN_14001de60(arg2, arg1);
    outputValue1 = 0;
    FUN_140d06bc0(arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value4 = outputValue1;
    const uint64_t callResult3 = FUN_140152c90(value4);
    const uint64_t callResult4 = FUN_142936c62(callResult3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cec98), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult4;
    return callResult4;
}
}   // namespace f4m_140e62400

// @f4 0x140e62550
namespace f4m_140e62550 {
// src: RTTI
class TESTopic : public TESForm
{
public:
    virtual ~TESTopic();
};

// src: RTTI
class TESTopicInfo : public TESForm
{
public:
    virtual ~TESTopicInfo();
};

struct Reader;

void FUN_140d06e20(Reader* reader, void* destination, uint32_t size, uint32_t align);
void FUN_140d06bc0(Reader* reader, uint32_t* value);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form ID from the reader and resolves it.
inline TESForm* ReadForm_140e62550(Reader* reader)
{
    uint32_t formID = 0;
    FUN_140d06bc0(reader, &formID);
    return FUN_140152c90(formID);
}

struct TopicLoadData_140e62550
{
    uint32_t        unk00;
    uint32_t        unk04;
    TESTopic*       topic;
    TESTopicInfo*   info;
    TESObjectREFR*  reference;
};

void FUN_140e62550(TopicLoadData_140e62550* data, Reader* reader)
{
    FUN_140d06e20(reader, &data->unk00, 4, 4);
    FUN_140d06e20(reader, &data->unk04, 4, 4);

    data->topic = dynamic_cast<TESTopic*>(ReadForm_140e62550(reader));
    data->info = dynamic_cast<TESTopicInfo*>(ReadForm_140e62550(reader));
    data->reference = dynamic_cast<TESObjectREFR*>(ReadForm_140e62550(reader));
}
}   // namespace f4m_140e62550

// @f4 0x140e62660
namespace f4m_140e62660 {
uint64_t FUN_140d09eb0(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);
uint64_t FUN_140d09aa0(uint64_t, uint64_t, uint32_t);

uint64_t FUN_140e62660(uint64_t arg1, uint64_t arg2)
{
    FUN_140d09eb0(arg2, arg1, 4, 4, 0);
    FUN_140d09eb0(arg2, arg1 + 0x4, 4, 4, 0);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    FUN_140d09aa0(arg2, value3, 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    FUN_140d09aa0(arg2, value5, 0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    return FUN_140d09aa0(arg2, value7, 0);
}
}   // namespace f4m_140e62660

// @f4 0x140e627d0
namespace f4m_140e627d0 {
// Returns the extra-data list at +0xe0.  src: reasoned name
extern "C" void* FUN_140da4320(void* aSelf);

// Finds the first entry with the given type.  src: reasoned name
extern "C" void* FUN_1405b5730(void* aList, int aType);

// Finds or creates the named child node.  src: reasoned name
extern "C" void* FUN_141c93980(void* aOwner, void* aName, bool aLookup, bool aCreate);

// The engine's global player object.  src: reasoned name
extern "C" void* DAT_145aa4388;

// The virtual table of a reference-counted object.  src: reasoned name
struct RefObjectVtbl
{
    void* m_pad000;                    // +0x00
    void (*m_pDestroy)(void* aSelf);   // +0x08
};

// A reference-counted object.  src: reasoned name
struct RefObject
{
    RefObjectVtbl* m_pVtbl;  // +0x00
    long m_iRefs;            // +0x08
};

// A smart pointer to a reference-counted object.  src: reasoned name
struct RefPtr
{
    RefObject* m_pObject;  // +0x00
};

// The part of a reference's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0x460];
    void* (*m_pfn460)(void* aSelf);  // +0x460
};

// The part of the global player's virtual table this routine reaches.  src: reasoned name
struct GlobalVtbl
{
    char pad000[0x590];
    void* (*m_pfn590)(void* aSelf);  // +0x590
};

// The reference object.  src: reasoned name
struct Self
{
    SelfVtbl* m_pVtbl;   // +0x00
    char pad008[0xd8];
    void* m_pFieldE0;    // +0xe0
};

// Resolves the scene-graph node for the reference's extra data.
// src: reasoned name
void FUN_140e627d0(Self* self, RefPtr* out)
{
    if (self == NULL)
        return;

    void* list = FUN_140da4320(self);
    void* found = FUN_1405b5730(list, 2);
    if (found == NULL)
        return;

    void* owner;
    if (self == (Self*)DAT_145aa4388)
        owner = ((GlobalVtbl*)((Self*)DAT_145aa4388)->m_pVtbl)->m_pfn590(DAT_145aa4388);
    else
        owner = self->m_pVtbl->m_pfn460(self);

    bool flag = true;
    RefObject* result = (RefObject*)FUN_141c93980(owner, (void*)((char*)found + 0x170), flag, flag);

    RefObject* old = out->m_pObject;
    if (old != result)
    {
        if (result != NULL)
            _InterlockedIncrement(&result->m_iRefs);
        out->m_pObject = result;
        if (old != NULL)
        {
            long refs = _InterlockedDecrement(&old->m_iRefs);
            if (refs == 0)
                old->m_pVtbl->m_pDestroy(old);
        }
    }
}
}   // namespace f4m_140e627d0

// @f4 0x140e62880
namespace f4m_140e62880 {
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
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void s149();
    virtual void s150();
    virtual void s151();
    virtual void s152();
    virtual void s153();
    virtual void s154();
    virtual void s155();
    virtual void s156();
    virtual void s157();
    virtual void s158();
    virtual void s159();
    virtual void s160();
    virtual void s161();
    virtual void s162();
    virtual void s163();
    virtual void s164();
    virtual void s165();
    virtual void s166();
    virtual void s167();
    virtual void s168();
    virtual void s169();
    virtual void s170();
    virtual void s171();
    virtual void s172();
    virtual void s173();
    virtual void s174();
    virtual void s175();
    virtual void s176();
    virtual void s177();
    virtual __int64 s178();
};
struct vc1 {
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
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual __int64 s140();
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
struct vc4 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char DAT_145aa4388[];
__int64 FUN_1405b5730(__int64, unsigned int);
__int64 FUN_140da4320();
__int64 FUN_141c93980(__int64, __int64, bool, bool);

void FUN_140e62880(__int64 a0, __int64 a1)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1012;
    __int64 v1027;
    __int64 v1036;
    __int64 v1037;
    __int64 v1043;
    __int64 v1053;
    __int64 v1073;
    __int64 v1083;
    __int64 v1088;
    __int64 v1097;
    __int64 v1115;
    __int64 t13;
    __int64 t19;
    __int64 t23;
    int t25;
    __int64 t29;
    int t31;
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    if ((__int64)(a0) != (__int64)0) {
        v1012 = (__int64)FUN_140da4320();
        v1027 = (__int64)FUN_1405b5730((__int64)(v1012), (unsigned int)((unsigned int)(v1005) + (unsigned int)2));
        v1036 = (__int64)(v1027);
        if (v1027 != (__int64)0) {
            v1037 = (__int64)((__int64)(*(__int64*)DAT_145aa4388));
            if (v1007 == v1037) {
                (*(__int64*)((char*)(v1037)));
                v1043 = (__int64)((vc0*)(v1037))->s178();
            } else {
                (*(__int64*)((char*)(v1007)));
                v1053 = (__int64)(v1007);
                v1043 = (__int64)((vc1*)(v1053))->s140();
            }
            v1073 = (__int64)FUN_141c93980((__int64)(v1043), (__int64)(v1036 + (__int64)368), true, true);
            if (v1073 != (__int64)0) {
                t13 = (__int64)((__int64)&*(int*)((char*)(v1073) + 8));
                _InterlockedIncrement((long*)(t13));
                (*(__int64*)((char*)(v1073)));
                v1083 = (__int64)(v1073);
                v1005 = (__int64)(v1073);
                v1088 = (__int64)((vc2*)(v1083))->s8();
                goto L140e6290c;
            }
        }
    }
    v1088 = (__int64)(v1005);
    L140e6290c:;
    v1097 = (__int64)(*(__int64*)((char*)(v1006)));
    if (v1097 != v1088) {
        if (v1088 != (__int64)0) {
            t19 = (__int64)((__int64)&*(int*)((char*)(v1088) + 8));
            _InterlockedIncrement((long*)(t19));
        }
        *(__int64*)((char*)(v1006)) = (__int64)(v1088);
        if (v1097 != (__int64)0) {
            t23 = (__int64)((__int64)&*(int*)((char*)(v1097) + 8));
            t25 = (int)_InterlockedDecrement((long*)(t23));
            if (t25 == (int)0) {
                (*(__int64*)((char*)(v1097)));
                ((vc3*)(v1097))->s1();
            }
        }
    }
    if (v1005 != (__int64)0) {
        t29 = (__int64)((__int64)&*(int*)((char*)(v1005) + 8));
        t31 = (int)_InterlockedDecrement((long*)(t29));
        if (t31 == (int)0) {
            (*(__int64*)((char*)(v1005)));
            v1115 = (__int64)(v1005);
            ((vc4*)(v1115))->s1();
        }
    }
    return;
}
}   // namespace f4m_140e62880

// @f4 0x140e62960
namespace f4m_140e62960 {
class Actor;
class BSFixedString;
class NiNode;

class NiPoint2
{
public:
    float x;
    float y;
};

class NiRefObject
{
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount() throw()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) throw() : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() throw()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            long lRefCount = _InterlockedDecrement(&pObject->m_uiRefCount);
            if (lRefCount == 0)
                pObject->DeleteThis();
        }
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSShaderProperty
{
public:
    void SetTexCoordOffset(const NiPoint2& arOffset) throw();
};

class NiAVObject : public NiRefObject
{
public:
    virtual void Unused10() throw();   // placeholder: slot not used here
    virtual void Unused18() throw();   // placeholder: slot not used here
    virtual NiNode* IsNode() throw();  // +0x20

    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    NiNode* m_pkParent;     // +0x28
};

class NiNode : public NiAVObject
{
};

class BSGeometry : public NiAVObject
{
public:
    uint64_t uiUnknown30;    // meaning unknown
    uint64_t uiUnknown38;    // meaning unknown
    uint64_t uiUnknown40;    // meaning unknown
    uint64_t uiUnknown48;    // meaning unknown
    uint64_t uiUnknown50;    // meaning unknown
    uint64_t uiUnknown58;    // meaning unknown
    uint64_t uiUnknown60;    // meaning unknown
    uint64_t uiUnknown68;    // meaning unknown
    uint64_t uiUnknown70;    // meaning unknown
    uint64_t uiUnknown78;    // meaning unknown
    uint64_t uiUnknown80;    // meaning unknown
    uint64_t uiUnknown88;    // meaning unknown
    uint64_t uiUnknown90;    // meaning unknown
    uint64_t uiUnknown98;    // meaning unknown
    uint64_t uiUnknownA0;    // meaning unknown
    uint64_t uiUnknownA8;    // meaning unknown
    uint64_t uiUnknownB0;    // meaning unknown
    uint64_t uiUnknownB8;    // meaning unknown
    uint64_t uiUnknownC0;    // meaning unknown
    uint64_t uiUnknownC8;    // meaning unknown
    uint64_t uiUnknownD0;    // meaning unknown
    uint64_t uiUnknownD8;    // meaning unknown
    uint64_t uiUnknownE0;    // meaning unknown
    uint64_t uiUnknownE8;    // meaning unknown
    uint64_t uiUnknownF0;    // meaning unknown
    uint64_t uiUnknownF8;    // meaning unknown
    uint64_t uiUnknown100;    // meaning unknown
    uint64_t uiUnknown108;    // meaning unknown
    uint64_t uiUnknown110;    // meaning unknown
    uint64_t uiUnknown118;    // meaning unknown
    uint64_t uiUnknown120;    // meaning unknown
    uint64_t uiUnknown128;    // meaning unknown
    uint64_t uiUnknown130;    // meaning unknown
    BSShaderProperty* pShaderProperty;   // +0x138 (name guessed)
};

class BSFaceGenAnimationData : public NiRefObject
{
};

struct HighProcessData
{
    uint64_t uiUnknown000;   // not used here
    uint64_t uiUnknown008;   // not used here
    uint64_t uiUnknown010;   // not used here
    uint64_t uiUnknown018;   // not used here
    uint64_t uiUnknown020;   // not used here
    uint64_t uiUnknown028;   // not used here
    uint64_t uiUnknown030;   // not used here
    uint64_t uiUnknown038;   // not used here
    uint64_t uiUnknown040;   // not used here
    void* pCurrentShout;   // +0x48 (TESShout*)
    uint32_t uiUnknown050;   // not used here
    float fVoiceTimeElapsed;   // +0x54
    float fVoiceRecoveryTime;   // +0x58
    float fHealthRegenDelay;   // +0x5C
    float fConditionRegenDelay;   // +0x60
    float fStaminaRegenDelay;   // +0x64
    float fAPRegenDelay;   // +0x68
    float fRadsRegenDelay;   // +0x6C
    void* pSandBoxLocation;   // +0x70 (const IAIWorldLocation*)
    uint64_t uiUnknown078;   // not used here
    uint64_t uiUnknown080;   // not used here
    uint64_t uiUnknown088;   // not used here
    uint64_t uiUnknown090;   // not used here
    uint64_t uiUnknown098;   // not used here
    uint64_t uiUnknown0A0;   // not used here
    uint64_t uiUnknown0A8;   // not used here
    uint64_t uiUnknown0B0;   // not used here
    uint64_t uiUnknown0B8;   // not used here
    uint64_t uiUnknown0C0;   // not used here
    uint64_t uiUnknown0C8;   // not used here
    uint64_t uiUnknown0D0;   // not used here
    uint64_t uiUnknown0D8;   // not used here
    uint64_t uiUnknown0E0;   // not used here
    uint64_t uiUnknown0E8;   // not used here
    uint64_t uiUnknown0F0;   // not used here
    uint64_t uiUnknown0F8;   // not used here
    uint64_t uiUnknown100;   // not used here
    uint64_t uiUnknown108;   // not used here
    uint64_t uiUnknown110;   // not used here
    uint64_t uiUnknown118;   // not used here
    uint64_t uiUnknown120;   // not used here
    uint64_t uiUnknown128;   // not used here
    uint64_t uiUnknown130;   // not used here
    uint64_t uiUnknown138;   // not used here
    uint64_t uiUnknown140;   // not used here
    uint64_t uiUnknown148;   // not used here
    uint64_t uiUnknown150;   // not used here
    uint64_t uiUnknown158;   // not used here
    uint64_t uiUnknown160;   // not used here
    uint64_t uiUnknown168;   // not used here
    float fMotionFeedbackTimer;   // +0x170
    float fLastBumpDirection;   // +0x174
    uint32_t uiUnknown178;   // not used here
    float fActivationHeight;   // +0x17C
    uint64_t uiUnknown180;   // not used here
    uint64_t uiUnknown188;   // not used here
    uint64_t uiUnknown190;   // not used here
    uint64_t uiUnknown198;   // not used here
    uint64_t uiUnknown1A0;   // not used here
    uint64_t uiUnknown1A8;   // not used here
    uint64_t uiUnknown1B0;   // not used here
    uint64_t uiUnknown1B8;   // not used here
    uint64_t uiUnknown1C0;   // not used here
    uint64_t uiUnknown1C8;   // not used here
    uint64_t uiUnknown1D0;   // not used here
    uint64_t uiUnknown1D8;   // not used here
    uint64_t uiUnknown1E0;   // not used here
    uint64_t uiUnknown1E8;   // not used here
    uint64_t uiUnknown1F0;   // not used here
    uint64_t uiUnknown1F8;   // not used here
    uint64_t uiUnknown200;   // not used here
    uint64_t uiUnknown208;   // not used here
    uint64_t uiUnknown210;   // not used here
    uint64_t uiUnknown218;   // not used here
    uint32_t uiUnknown220;   // not used here
    float fFadeAlpha;   // +0x224
    void* pTeleportFadeRef;   // +0x228 (TESObjectREFR*)
    float fElevatorFadeTimer;   // +0x230
    uint32_t uiUnknown234;   // not used here
    uint64_t uiUnknown238;   // not used here
    uint64_t uiUnknown240;   // not used here
    uint64_t uiUnknown248;   // not used here
    uint32_t uiUnknown250;   // not used here
    float fHeadTrackTargetTimer;   // +0x254
    uint64_t uiUnknown258;   // not used here
    uint32_t uiUnknown260;   // not used here
    float fHeadTrackHoldOffsetHoldTimer;   // +0x264
    float fHeadTrackTargetOffsetTimer;   // +0x268
    uint32_t uiEyeTrackHandle;   // +0x26C
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph,
        bool abTestChildren) throw();
};

namespace EyeTrackingService
{
    unsigned int AddEyeTarget(const NiPointer<BSGeometry>& arspGeometry, const NiPointer<NiNode>& arspHead,
        const NiPointer<NiAVObject>& arspTarget, const NiPointer<BSFaceGenAnimationData>& arspFaceGenData) throw();
}

extern unsigned int DAT_142d1076c;   // invalid eye target handle
extern BSFixedString DAT_145ac7508;  // strLookupHead
extern NiPoint2 DAT_145ac7500;       // PlayerEyeSwapUV
extern NiPoint2 DAT_145c08fd8;
void FUN_140e62880(const Actor* apActor, NiPointer<BSGeometry>& arspGeometry) throw();   // FindActorEyeGeometry

namespace
{
// src: PC_PDB_2019 0x140e62960
void SetupEyeTrackingTarget(HighProcessData& arData, const Actor* apActor, NiAVObject* apTarget,
    BSFaceGenAnimationData* apFaceAnimData) throw()
{
    if (arData.uiEyeTrackHandle != DAT_142d1076c)
        return;

    NiPointer<BSGeometry> spgeo;
    FUN_140e62880(apActor, spgeo);
    if (!spgeo)
        return;

    NiAVObject* pRoot = spgeo->m_pkParent->m_pkParent;
    NiAVObject* pHead = BSUtilities::GetObjectByName(pRoot, DAT_145ac7508, true, true);
    if (!pHead)
        return;

    void** vt = *(void***)pHead;
    NiNode* pHeadNode = ((NiNode* (*)(NiAVObject*))vt[4])(pHead);
    if (pHeadNode)
    {
        NiPointer<BSFaceGenAnimationData> spfacegen(apFaceAnimData);
        arData.uiEyeTrackHandle = EyeTrackingService::AddEyeTarget(spgeo, pHeadNode, apTarget, spfacegen);
        if (spgeo->pShaderProperty)
        {
            spgeo->pShaderProperty->SetTexCoordOffset(DAT_145ac7500);
            DAT_145ac7500 = DAT_145c08fd8;
        }
    }
}
}
}   // namespace f4m_140e62960

// @f4 0x140e62e30
namespace f4m_140e62e30 {
struct Reference_140e62e30;

extern uint32_t DAT_1438cce04;
void FUN_14000a8a0(uint32_t* handle, Reference_140e62e30* reference);
void FUN_140e62b60(void* self, void* a, void* b, void* c);

struct Reference_140e62e30
{
    uint8_t unk00[0x28];
    uint32_t handleBits;  
};

struct Object_140e62e30
{
    uint8_t unk00[0x234];
    uint32_t handles[6];          
    uint8_t hasRef[6];            
};

void FUN_140e62e30(Object_140e62e30* self, void* a, void* b, int index, Reference_140e62e30* reference, void* extra)
{
    uint32_t handle;
    if (reference && (reference->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, reference);
        handle = resolved;
    }

    self->handles[index] = handle;
    self->hasRef[index] = reference != 0;

    if (reference)
        FUN_140e62b60(self, a, b, extra);
}
}   // namespace f4m_140e62e30

// @f4 0x140e62ec0
namespace f4m_140e62ec0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0xd];
    int m28; // +0x28
};

struct StackObj58
{
    int m0; // +0x0
};

extern int DAT_1438cce04;
void* FUN_14000a8a0(void*, void*, void*, int);
void* FUN_140e62b60(void*, void*, void*, void*);

void FUN_140e62ec0(void* apArg1, void* apArg2, void* apArg3, int apArg4, Object* apArg5, void* apArg6)
{
    StackObj58 tmp;
    void* result;
    void* result2;
    unsigned char value;
    if (apArg5 != 0)
    {
        if ((apArg5->m1a == 0x41 ? apArg5 : 0) == 0)
        {
            goto L_38;
        }
        value = 1;
    }
    else
    {
        L_38: ;
        value = 0;
    }
    ((unsigned char*)apArg1)[(__int64)apArg4 + 588] = value;
    int value3;
    if (apArg5 != 0 && (apArg5->m28 & 0x3ff) == 0)
    {
        value3 = DAT_1438cce04;
    }
    else
    {
        result = FUN_14000a8a0(&tmp, apArg5, apArg3, apArg4);
        value3 = tmp.m0;
    }
    ((int*)apArg1)[(__int64)apArg4 + 141] = value3;
    if (value != 0)
    {
        result2 = FUN_140e62b60(apArg1, apArg2, apArg3, apArg6);
    }
}
}   // namespace f4m_140e62ec0

// @f4 0x140e62f90
namespace f4m_140e62f90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x234];
    int m234; // +0x234
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj50
{
    void* m0; // +0x0
};


extern int DAT_1438cce04;
void* FUN_14000ab60(void*, void*, void*, int);
void* FUN_140e62b60(void*, void*, void*, void*);
void* FUN_140e62e30(void*, void*, void*, int, void*, void*);

void FUN_140e62f90(void* apArg1, void* apArg2, void* apArg3, int apArg4, unsigned char apArg5, void* apArg6)
{
    StackObj50 tmp;
    Object* sub = (Object*)((uint8_t*)apArg1 + (__int64)apArg4 * 4);
    tmp.m0 = 0;
    FUN_14000ab60(&sub->m234, &tmp, apArg3, apArg4);
    sub->m234 = DAT_1438cce04;
    ((unsigned char*)apArg1)[(__int64)apArg4 + 588] = 0;
    Object2* value8;
    if (apArg5 != 0 && tmp.m0 != 0)
    {
        void* value3 = tmp.m0;
        FUN_140e62e30(apArg1, apArg2, apArg3, 0, tmp.m0, apArg6);
        value8 = (Object2*)value3;
    }
    else
    {
        void* value5 = tmp.m0;
        FUN_140e62b60(apArg1, apArg2, apArg3, apArg6);
        value8 = (Object2*)value5;
    }
    if (value8 != 0)
    {
        Object3* sub2 = (Object3*)&value8->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub2->vf1();
        }
    }
}
}   // namespace f4m_140e62f90
