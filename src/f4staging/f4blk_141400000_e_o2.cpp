// src/f4staging/f4blk_141400000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSScript_IVirtualMachine.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14140e300
namespace f4m_14140e300 {
class Actor;
class TESTopic;
class TESTopicInfo;

namespace GameScript {

void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

namespace {
void SayTopic(TESObjectREFR* apSpeaker, TESTopic* apTopic, TESTopicInfo* apTopicInfo, Actor* apActorToSpeakAs, TESObjectREFR* apTarget, bool abSpeakInPlayersHead);
}

// src: STRING "Say" (native function of the script class ObjectReference)
void mem_ObjectReference_Say(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apRef, TESTopic* apTopic, Actor* apActorToSpeakAs, bool abSpeakInPlayersHead, TESObjectREFR* apTarget)
{
    if (apTopic)
        SayTopic(apRef, apTopic, nullptr, apActorToSpeakAs, apTarget, abSpeakInPlayersHead);
    else
        LogFormError(apRef, "cannot speak a None topic info", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

}
}   // namespace f4m_14140e300

// @f4 0x14140e360
namespace f4m_14140e360 {
struct ScriptLog;
struct ObjectReference;
struct Keyword;
struct Package;
struct PackageManager;

struct PackageMatch {
    uintptr_t reserved00;
    uintptr_t reserved08;
    uintptr_t reserved10;
    uintptr_t reserved18;
    Package* package;
};

extern PackageManager* DAT_1458d0778;
extern PackageMatch* FUN_1407fa8e0(PackageManager*, uint32_t, uint32_t, ObjectReference*, ObjectReference*, const void*, const void*, Keyword*);
extern void FUN_14140dfb0(ObjectReference*, Package*, PackageMatch*, ObjectReference*, ObjectReference*, bool);
extern void FUN_141359110(ObjectReference*, const char*, ScriptLog*, uint32_t, uint32_t);

void FUN_14140e360(ScriptLog* log, uint32_t stackId, ObjectReference* subject, Keyword* keyword,
                   ObjectReference* target, bool usePlayer, ObjectReference* partner)
{
    if (keyword) {
        Package* package = 0;
        PackageMatch* match = FUN_1407fa8e0(DAT_1458d0778, 0, 0, subject, partner, 0, 0, keyword);
        if (match) {
            package = match->package;
        }
        return FUN_14140dfb0(subject, package, match, target, partner, usePlayer);
    }
    return FUN_141359110(subject, "no keyword supplied", log, stackId, 2);
}
}   // namespace f4m_14140e360

// @f4 0x14140e410
namespace f4m_14140e410 {
struct RefObject
{
    virtual void release(int);
    uint32_t refCount;
};

struct BGSObjectInstance
{
    uint64_t data;
    RefObject* object;
};

void* FUN_14008a430(void*);
int16_t FUN_14008b350(void*);
void FUN_1402f7b50(void*, void*, void*);
void FUN_140d828f0(void*, void*, void*, int, int, void*, bool);
void FUN_141359110(void*, const char*, void*, unsigned int, int);

void FUN_14140e410(void* apVM, unsigned int auiStackID, void* apSelf, void* arg1)
{
    void* form = *(void**)((uint8_t*)apSelf + 0xe0);
    void* instanceData = FUN_14008a430(*(void**)((uint8_t*)apSelf + 0x100));
    BGSObjectInstance objInstance;
    FUN_1402f7b50(&objInstance, form, instanceData);

    if (arg1 != 0)
    {
        int count = FUN_14008b350(*(void**)((uint8_t*)apSelf + 0x100));
        bool flag = false;
        FUN_140d828f0(arg1, apSelf, &objInstance, count, 0, 0, flag);
    }
    else
    {
        FUN_141359110(apSelf, "cannot be stolen by a None actor", apVM, auiStackID, 2);
    }

    RefObject* object = objInstance.object;
    if (object != 0)
    {
        if (_InterlockedDecrement((long*)&object->refCount) == 0)
        {
            object->release(1);
        }
    }
}
}   // namespace f4m_14140e410

// @f4 0x14140e4f0
namespace f4m_14140e4f0 {
class Arg2;

class Arg2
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
	virtual void V13(unsigned int);
	char pad08[0xf8];
	unsigned __int64 u100;
};

void FUN_1400896f0(unsigned __int64, unsigned __int64);

void FUN_14140e4f0(void*, void*, Arg2* apArg2, unsigned __int64 auiArg3)
{
	FUN_1400896f0(apArg2->u100, auiArg3);
	apArg2->V13(0x80000000);
}
}   // namespace f4m_14140e4f0

// @f4 0x14140e530
namespace f4m_14140e530 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

struct Target
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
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
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot(void* arg);
};

void* FUN_140699ae0(void* memory, void* arg) throw();
inline void* NewItem(void* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x18, 0, false);
    return memory ? FUN_140699ae0(memory, source) : 0;
}
//(void* memory, void* arg) throw();

void FUN_14140e530(void* unused0, void* unused1, Target* target, void* source)
{
    target->Slot(source ? NewItem(source) : 0);
}
}   // namespace f4m_14140e530

// @f4 0x14140eb30
namespace f4m_14140eb30 {
struct ScriptSource;
struct ScriptVariableName;

// src: reasoned name from the variable lookup and diagnostic.
struct ScriptVariableTable {
    uintptr_t unk00;
};

struct ScriptVariableContext {
    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t unk28;
    uintptr_t unk30;
    uintptr_t unk38;
    uintptr_t unk40;
    ScriptVariableTable variables;
};

bool FUN_14081d3d0(ScriptVariableTable* variables, const ScriptVariableName* name, bool lookupFlag);
const char* FUN_141b41fe0(const ScriptVariableName* name);
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141359110(ScriptVariableContext* context, const char* message, const ScriptSource* source,
                   unsigned int line, int severity);

// src: reasoned name for the lookup that reports a missing variable.
void FindScriptVariableOrReport(const ScriptSource* source, unsigned int line, ScriptVariableContext* context,
                                const ScriptVariableName* name, bool lookupFlag) {
    if (!FUN_14081d3d0(&context->variables, name, lookupFlag)) {
        char message[1024];
        FormatTextBuffer(message, sizeof(message), "cannot find variable named %s", FUN_141b41fe0(name));
        FUN_141359110(context, message, source, line, 2);
    }
}
}   // namespace f4m_14140eb30

// @f4 0x14140ebd0
namespace f4m_14140ebd0 {
extern char DAT_142da9308[];
int FUN_1400431d0(char*, size_t, const char*, ...);
uint8_t FUN_14081d410(void*, void*, float);
void* FUN_141b41fe0(void*);
void FUN_141359110(void*, const char*, void*, uint32_t, int);

void FUN_14140ebd0(void* a, uint32_t b, void* c, void* d, float e)
{
    char buf[0x400];
    if (!FUN_14081d410((uint8_t*)c + 0x48, d, e))
    {
        FUN_1400431d0(buf, 0x400, DAT_142da9308, FUN_141b41fe0(d));
        FUN_141359110(c, buf, a, b, 2);
    }
}
}   // namespace f4m_14140ebd0

// @f4 0x14140ec70
namespace f4m_14140ec70 {
struct ScriptVM;
struct FixedString;
struct VariableTable
{
    void* entries;
};

struct Reference
{
    void* dispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formData;
    void* baseObject;
    float rotation[3];
    float position[3];
    void* parentCell;
    VariableTable variables;
};
bool FUN_14081d3f0(VariableTable* variables, const FixedString& name, uint32_t value);
const char* FUN_141b41fe0(const FixedString* name);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_141359110(Reference* reference, const char* message, ScriptVM* vm,
                   uint32_t stackId, uint32_t severity);

void FUN_14140ec70(ScriptVM* vm, uint32_t stackId, Reference* reference,
                   const FixedString& name, uint32_t value)
{
    if (!FUN_14081d3f0(&reference->variables, name, value))
    {
        char message[1024];
        FUN_1400431d0(message, sizeof(message), "cannot find variable named %s", FUN_141b41fe0(&name));
        FUN_141359110(reference, message, vm, stackId, 2);
    }
}
}   // namespace f4m_14140ec70

// @f4 0x14140ed10
namespace f4m_14140ed10 {
class BGSKeyword;
void FUN_1403f7280(TESObjectREFR* apRef, BGSKeyword* apKeyword, bool abActive);

namespace GameScript {

void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: STRING "SetAttractionActive" (native function of the script class ObjectReference)
void mem_ObjectReference_SetAttractionActive(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apRef, BGSKeyword* apKeyword, bool abActive)
{
    if (apKeyword)
        FUN_1403f7280(apRef, apKeyword, abActive);
    else
        LogFormError(apRef, "No keyword specified.", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

}
}   // namespace f4m_14140ed10

// @f4 0x14140ed50
namespace f4m_14140ed50 {
namespace BSScript
{
    class IVirtualMachine;
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

    Handle handle;
};

typedef BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class ExtraDataList
{
public:
    void SetDirectAtTarget(ObjectRefHandle target);
};

class TESObjectREFR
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(uint32_t changeFlags);  // slot 13

    ObjectRefHandle GetHandle();

    uint8_t unk08[0x100 - 8];
    ExtraDataList* spExtraList;  // 100
};

extern ObjectRefHandle DAT_1438cce04;

// Papyrus ObjectReference.SetDirectAtTarget: stores the target's handle in the reference's extra data.
void FUN_14140ed50(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, TESObjectREFR* arg1)
{
    apSelf->Slot13(0x80000000);
    apSelf->spExtraList->SetDirectAtTarget(arg1 ? ObjectRefHandle(arg1->GetHandle()) : DAT_1438cce04);
}
}   // namespace f4m_14140ed50

// @f4 0x14140edc0
namespace f4m_14140edc0 {
// GameScript::`anonymous namespace'::SetScaleFunctor::SaveImpl
// src: PC_PDB_2019 0x14140edc0
namespace BSStorageDefs { enum ErrorCode { kSuccess = 0 }; }

struct StreamBuffer_14140edc0
{
    char pad[0x10];
    char* pCurrent; // +0x10
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const char* apBytes); // slot 5
    template <class T> __forceinline bool Save(T aValue)
    {
        if (bUseStreamBuffer && pStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
                return false;
            T*& rpCur = (T*&)pStreamBuffer->pCurrent;
            *rpCur++ = aValue;
            return true;
        }
        return Write(sizeof(T), (const char*)&aValue) == BSStorageDefs::kSuccess;
    }
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
public:
    volatile long iRefCount;               // +0x08
    StreamBuffer_14140edc0* pStreamBuffer; // +0x10
    bool bUseStreamBuffer;                 // +0x18
};

class TESObjectREFR;
template <int A, int B> class BSUntypedPointerHandle { public: unsigned int uiHandle; };
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

namespace GameScript {

bool SaveObjectReferenceHandle(BSStorage& arStorage, const BSPointerHandle<TESObjectREFR>& arHandle);

class DelayFunctor
{
public:
    virtual ~DelayFunctor();
    virtual bool SaveImpl(BSStorage& arStorage) const;
    volatile long iRefCount;
    unsigned int uiStackID;
};

namespace {

class SetScaleFunctor : public DelayFunctor
{
public:
    virtual bool SaveImpl(BSStorage& arStorage) const;
    BSPointerHandle<TESObjectREFR> hRef; // +0x10
    float fScale;                        // +0x14
};

bool SetScaleFunctor::SaveImpl(BSStorage& arStorage) const
{
    return SaveObjectReferenceHandle(arStorage, hRef) && arStorage.Save(fScale);
}

}

}
}   // namespace f4m_14140edc0

// @f4 0x14140ee70
namespace f4m_14140ee70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3];
    float m14; // +0x14
    Object5* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(int, void*);
};

struct Object3
{
    uint8_t pad0[0xb0];
    Object4* mb0; // +0xb0
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern Object3* DAT_1458d3308;
unsigned char FUN_14135ba10(void*, void*, void*);

unsigned char FUN_14140ee70(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    float tmp;
    int value3;
    unsigned char result;
    int result2;
    void* value8;
    Object5* value9;
    void* value6;
    void* value7;
    void* result3;
    result = FUN_14135ba10(apArg2, &apArg1->m10, apArg4);
    unsigned char value5;
    if (result != 0)
    {
        result2 = apArg2->vf4(4, &tmp);
        if (result2 != 0)
        {
            value3 = result2;
            goto L_49;
        }
        apArg1->m14 = tmp;
        value5 = 1;
    }
    else
    {
        value3 = result;
        L_49: ;
        value5 = 0;
    }
    if ((void*)DAT_1458d3308->mb0 != (void*)apArg1->m18)
    {
        value8 = DAT_1458d3308->mb0;
        value9 = apArg1->m18;
        if (DAT_1458d3308->mb0 != 0)
        {
            value6 = apArg1->m18;
            value7 = DAT_1458d3308->mb0;
            _InterlockedIncrement((long*)&DAT_1458d3308->mb0->m8);
            value8 = value7;
            value9 = (Object5*)value6;
        }
        apArg1->m18 = (Object5*)value8;
        if (value9 != 0)
        {
            if (_InterlockedDecrement((long*)&value9->m8) == 0)
            {
                result3 = value9->vf0(1);
            }
        }
    }
    return value5;
}
}   // namespace f4m_14140ee70
