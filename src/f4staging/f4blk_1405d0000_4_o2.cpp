// src/f4staging/f4blk_1405d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x1405d4000
namespace f4m_1405d4000 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1405d4000(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1405d4000

// @f4 0x1405d4060
namespace f4m_1405d4060 {
// FUN_1405d4060: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1405d4060;

class Checker_1405d4060 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1405d4060* a_item);  // 20
};

struct Callback_1405d4060 {
    bool*              result;   // 00
    Checker_1405d4060* checker;  // 08

    uint32_t FUN_1405d4060(void* a_key, Item_1405d4060* a_item);
};

uint32_t Callback_1405d4060::FUN_1405d4060(void* a_key, Item_1405d4060* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1405d4060

// @f4 0x1405d40a0
namespace f4m_1405d40a0 {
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
int FUN_1405d40a0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1405d40a0

// @f4 0x1405d40d0
namespace f4m_1405d40d0 {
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
int FUN_1405d40d0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1405d40d0

// @f4 0x1405d4100
namespace f4m_1405d4100 {
struct Object;
struct Owner;
Owner* FUN_1405e2f30(Object* object);
void FUN_1405f5e80(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1405d4100(Object* object)
{
    FUN_1405f5e80(FUN_1405e2f30(object), object);
}
}   // namespace f4m_1405d4100

// @f4 0x1405d4130
namespace f4m_1405d4130 {
struct Object;
struct Owner;
Owner* FUN_1405e2f30(Object* object);
void FUN_1405f8240(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1405d4130(Object* object)
{
    FUN_1405f8240(FUN_1405e2f30(object), object);
}
}   // namespace f4m_1405d4130

// @f4 0x1405d4160
namespace f4m_1405d4160 {
// The parameter block handed to the second call.  src: reasoned name
struct CallParams
{
    int m_iField0;    // +0x00
    void* m_pField8;  // +0x08
};

extern "C" void* FUN_1405e2f30(void* aObject);
extern "C" void FUN_1405f4e10(void* aTarget, CallParams* aParams);

// Resolves the object and applies the parameters to it.  src: reasoned name
void FUN_1405d4160(void* aObject, int aValue)
{
    if (!aObject)
        return;

    CallParams params;
    params.m_iField0 = aValue;
    params.m_pField8 = aObject;

    FUN_1405f4e10(FUN_1405e2f30(aObject), &params);
}
}   // namespace f4m_1405d4160

// @f4 0x1405d4190
namespace f4m_1405d4190 {
struct Object;
struct Owner;
Owner* FUN_1405e2fd0(Object* object);
void FUN_1405f6030(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1405d4190(Object* object)
{
    FUN_1405f6030(FUN_1405e2fd0(object), object);
}
}   // namespace f4m_1405d4190

// @f4 0x1405d41c0
namespace f4m_1405d41c0 {
struct Object;
struct Owner;
Owner* FUN_1405e2fd0(Object* object);
void FUN_1405f83e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1405d41c0(Object* object)
{
    FUN_1405f83e0(FUN_1405e2fd0(object), object);
}
}   // namespace f4m_1405d41c0

// @f4 0x1405d41f0
namespace f4m_1405d41f0 {
struct Values
{
    uint32_t first;
    uint64_t second;
};

void* FUN_1405e2fd0();
void FUN_1405f5110(void* object, Values* values);

void FUN_1405d41f0(uint32_t first, uint64_t second)
{
    Values values;
    values.first = first;
    values.second = second;
    void* object = FUN_1405e2fd0();
    FUN_1405f5110(object, &values);
}
}   // namespace f4m_1405d41f0

// @f4 0x1405d4250
namespace f4m_1405d4250 {
class TESForm;
void FUN_140151e30(TESForm *) throw();
class __declspec(novtable) TESForm {
public:
  TESForm() { FUN_140151e30(this); }
  virtual ~TESForm();
  void *SourceFiles;
  unsigned iFormFlags, iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};

class BGSStoryManagerTreeForm : public TESForm {
public:
  BGSStoryManagerTreeForm() : lastVisitorID(0) {}
  virtual ~BGSStoryManagerTreeForm();
  unsigned lastVisitorID;
};

struct BGSLocalizedString;
void FUN_1401b2cf0(BGSLocalizedString *) throw();
struct BGSLocalizedString {
  const char *text;
  BGSLocalizedString() { FUN_1401b2cf0(this); }
};
class TESFullName {
public:
  virtual ~TESFullName();
  BGSLocalizedString strFullName;
};

void FUN_141b10fd0(BSTArrayHeapAllocator *) throw();
void FUN_141b10d00(BSTArrayBase *) throw();
template <class T> class BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;

public:
  BSTArray() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&count);
  }
};

extern char DAT_1436eb46c, DAT_143715ca0;
extern unsigned DAT_143845978[];
template <class K, class V> struct BSTHashMapTraits {
  unsigned char policy;
};
template <class K, class V> struct BSTScatterTableKernel {
  unsigned char hashPolicy;
  unsigned uiSize, uiFree, uiLastFree;
  const void *pTerminator;
  explicit BSTScatterTableKernel(const void *end)
      : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(end) {}
};
template <class K, class V>
struct BSTScatterTableBase : BSTScatterTableKernel<K, V> {
  unsigned char allocator;
  void *pTable;
  explicit BSTScatterTableBase(const void *end)
      : BSTScatterTableKernel<K, V>(end), pTable(0) {}
};
template <class K, class V>
struct BSTHashMap : BSTHashMapTraits<K, V>, BSTScatterTableBase<K, V> {
  explicit BSTHashMap(const void *end) : BSTScatterTableBase<K, V>(end) {}
};

struct BSReadWriteLock;
BSReadWriteLock FUN_141b10910() throw();
struct BSReadWriteLock {
  unsigned uiWriterThread;
  volatile unsigned uiLock;
  BSReadWriteLock() {}
};
struct BSFixedString;
void FUN_141b41ca0(BSFixedString *) throw();
struct BSFixedString {
  const void *pData;
  BSFixedString() { FUN_141b41ca0(this); }
};
struct QUEST_DATA {
  float delay;
  unsigned short flags;
  unsigned char priority, type;
  QUEST_DATA() : delay(0), flags(0), priority(0), type(0) {}
};
struct BSTSmallIndexScatterTable {
  void *access;
  unsigned *pTableA;
  unsigned uiSize, uiMask, uiAvail, uiLastFree;
  BSTSmallIndexScatterTable()
      : pTableA(DAT_143845978), uiSize(2), uiMask(1), uiAvail(0),
        uiLastFree(0) {}
};
struct TESCondition;
void FUN_14072aa00(TESCondition *) throw();
struct TESCondition {
  void *pHead;
  TESCondition() { FUN_14072aa00(this); }
};
template <class C> struct DynamicMemoryManagementPol {};
template <class C, int Max, template <class> class Storage>
struct BSStringT : Storage<C> {
  C *pString;
  unsigned short sLen, sMaxLen;
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};
class BGSQuestInstanceText;
class TESFile;
class BGSBaseAlias;
class BGSLocation;
class BGSDialogueBranch;
class TESTopic;
class BGSScene;
class TESQuestStage;
class BGSQuestObjective;
class TESGlobal;
class BGSStoryEvent;
class QueuedPromoteQuestTask;
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
template <class A, class B> struct BSTTuple {
  A first;
  B second;
};
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
template <class T, unsigned Count> class BSTSmallArray;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSTSmallArray<RefHandle, 1> QuestAliasHandles;
typedef BSTHashMap<BGSDialogueBranch *, BSTArray<TESTopic *> *>
    QuestDialogueMap;
struct QuestBranchMap : QuestDialogueMap {
  QuestBranchMap() : QuestDialogueMap(&DAT_143715ca0) {}
};

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
  TESQuest();
  virtual ~TESQuest();
  BSTArray<BGSQuestInstanceText *> InstanceDataA;
  unsigned uiCurrentInstanceID;
  BSTArray<BSTTuple<TESFile *, unsigned>> FileOffsetA;
  BSTArray<BGSBaseAlias *> pAliasesA;
  BSTHashMap<unsigned, BGSLocation *> pAliasedLocMap;
  BSTArray<QuestAliasHandles> hAliasedHandlesA;
  BSReadWriteLock AliasAccessLock;
  BGSLocation *pNonDormantLocation;
  TESGlobal *pQuestCompleteXPGlobal;
  BSFixedString cSWFFile;
  QUEST_DATA data;
  unsigned uiEventID;
  BSTArray<TESQuestStage *> m_listStages;
  BSTArray<BGSQuestObjective *> m_listObjectives;
  BSTSmallIndexScatterTable StageTable, ObjectiveTable, AliasesTable;
  TESCondition objConditions, StoryManagerConditions;
  QuestBranchMap BranchedDialogueA[2];
  BSTArray<TESTopic *> TopicsA[6];
  BSTArray<BGSScene *> ScenesA;
  BSTArray<TESGlobal *> *pTextGlobalA;
  unsigned uiTotalRefsAliased;
  unsigned short usCurrentStage;
  bool bAlreadyRun;
  BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
  const BGSStoryEvent *pStartEventData;
  NiPointer<QueuedPromoteQuestTask> spPromoteTask;
  BSTArray<RefHandle> PromotedRefsArray;
};

// src: PC_PDB_2019 0x1405d4250
TESQuest::TESQuest()
    : pAliasedLocMap(&DAT_1436eb46c), AliasAccessLock(FUN_141b10910()),
      pTextGlobalA(0), uiTotalRefsAliased(0) {
  pNonDormantLocation = 0;
  pQuestCompleteXPGlobal = 0;
  data.flags |= 0x100;
  usCurrentStage = 0;
  pStartEventData = 0;
  uiCurrentInstanceID = 0;
  bAlreadyRun = false;
  cFormType = 80;
  uiEventID = ~0u;
}
static_assert(sizeof(TESQuest) == 752, "quest layout");
}   // namespace f4m_1405d4250

// @f4 0x1405d4860
namespace f4m_1405d4860 {
// Gives the form its default data: no non-dormant location or completion XP global, event ID 0xFFFFFFFF, flag
// 0x100 set, stage 0, no start event, instance 0, not yet run.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class BGSLocation;
class TESGlobal;
class BGSStoryEvent;

// Private stand-ins until include/ has the types; fields after CommonLibF4 BGSStoryManagerTreeForm.h.
struct QUEST_DATA
{
    float questDelayTime;
    uint16_t flags;
    int8_t priority;
    int8_t questType;
};

// src: RTTI (TESQuest)
class TESQuest
{
public:
    virtual ~TESQuest();
    void FUN_1405d4860();   // InitializeData (src: CommonLibF4 TESForms.h, slot 0x07)

    unsigned char unknown008[0x48];
    uint32_t currentInstanceID;
    unsigned char unknown054[0x84];
    BGSLocation* nonDormantLocation;
    TESGlobal* questCompleteXPGlobal;
    unsigned char unknown0E8[0x8];
    QUEST_DATA data;
    uint32_t eventID;
    unsigned char unknown0FC[0x1B8];
    uint16_t currentStage;
    bool alreadyRun;
    unsigned char unknown2B7[0x11];
    const BGSStoryEvent* startEventData;
};

void TESQuest::FUN_1405d4860()
{
    nonDormantLocation = 0;
    questCompleteXPGlobal = 0;
    eventID = 0xFFFFFFFF;
    data.flags |= 0x100;
    currentStage = 0;
    startEventData = 0;
    currentInstanceID = 0;
    alreadyRun = false;
}
}   // namespace f4m_1405d4860

// @f4 0x1405d48b0
namespace f4m_1405d48b0 {
struct Object;
struct Object2;

struct Object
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
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void* vf76();
    uint8_t pad8[0x30];
    unsigned char m38; // +0x38
    uint8_t pad39[0xaf];
    unsigned char me8; // +0xe8
    uint8_t pade9[0x17];
    unsigned char m100; // +0x100
    uint8_t pad101[0x17];
    unsigned char m118; // +0x118
    uint8_t pad119[0x1f];
    void* m138; // +0x138
    int m140; // +0x140
    uint8_t pad144[0x4];
    int m148; // +0x148
    int m14c; // +0x14c
    uint8_t pad150[0x8];
    void* m158; // +0x158
    int m160; // +0x160
    uint8_t pad164[0x4];
    int m168; // +0x168
    int m16c; // +0x16c
    uint8_t pad170[0x28];
    unsigned char m198; // +0x198
    uint8_t pad199[0x10f];
    Object2* m2a8; // +0x2a8
    uint8_t pad2b0[0x18];
    void* m2c8; // +0x2c8
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int DAT_1438cce00;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_143845978[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458d4170[];
void* FUN_1405e0600(Object*);
void FUN_1405e5cd0(void*, unsigned char);
void* FUN_1405e5da0(void*, unsigned char);
void* FUN_1405e5e70(void*, unsigned char);
void* FUN_14072aec0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);
void* FUN_141b16980(void*, int);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_1405d48b0(Object* apArg1)
{
    void* result = apArg1->vf76();
    FUN_14072aec0(result);
    FUN_14072aec0(&apArg1->m198);
    FUN_1405e5e70(&apArg1->m100, 1);
    if (apArg1->m138 != DAT_143845978)
    {
        FUN_141b16980(apArg1->m138, apArg1->m140);
        apArg1->m148 = apArg1->m140;
        apArg1->m14c = apArg1->m140 - 1;
    }
    FUN_1405e5da0(&apArg1->m118, 1);
    if (apArg1->m158 != DAT_143845978)
    {
        FUN_141b16980(apArg1->m158, apArg1->m160);
        apArg1->m168 = apArg1->m160;
        apArg1->m16c = apArg1->m160 - 1;
    }
    FUN_1405e0600(apArg1);
    void* value16 = apArg1->m2a8;
    if (apArg1->m2a8 != 0)
    {
        Object2* value11 = apArg1->m2a8;
        if (apArg1->m2a8->m0 != 0)
        {
            Object2* value9 = apArg1->m2a8;
            FUN_141b111f0(apArg1->m2a8);
            value9->m10 = 0;
            value11 = value9;
        }
        FUN_141b10fc0(&value11->m10);
        FUN_141b11250(value11);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value11, 0);
        apArg1->m2a8 = 0;
        value16 = value11;
    }
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41ed0(&apArg1->me8, DAT_1458d4170);
    void* value22 = apArg1->m2c8;
    if (DAT_1438cce00 != 2)
    {
        void* value20 = apArg1->m2c8;
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        value22 = value20;
    }
    FUN_141b0f2e0(DAT_1438cc980, value22, 0);
    apArg1->m2c8 = 0;
    FUN_1405e5cd0(&apArg1->m38, 1);
}
}   // namespace f4m_1405d48b0

// @f4 0x1405d4a70
namespace f4m_1405d4a70 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

// src: RTTI
class BSFixedString
{
public:
	BSFixedString(const char* string) throw();
	~BSFixedString() throw();

	const char* data;
};

// Stand-in for a stored BSFixedString; its assignment is FUN_141b41ed0.
class StoredName_FUN_141b41ed0
{
public:
	StoredName_FUN_141b41ed0& operator=(const BSFixedString& other) throw();

	const char* data;
};

struct PlayerDefault_1405d4a70
{
	char pad00[8];
	StoredName_FUN_141b41ed0 name;      // 0x08
	char pad10[0x48 - 0x10];
};

extern PlayerDefault_1405d4a70* DAT_1459dafb8;

PlayerDefault_1405d4a70* FUN_140579f40(PlayerDefault_1405d4a70* self, int a, uint32_t b) throw();

void FUN_1405d4a70()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x48, 0, false);
	if (memory)
		DAT_1459dafb8 = FUN_140579f40((PlayerDefault_1405d4a70*)memory, 0, 0xfffffffe);
	else
		DAT_1459dafb8 = 0;
	char buffer[260];
	strcpy_s(buffer, sizeof(buffer), "Player Default");
	DAT_1459dafb8->name = BSFixedString(buffer);
}
}   // namespace f4m_1405d4a70

// @f4 0x1405d4b30
namespace f4m_1405d4b30 {
// Reference: saved FNV singleton material teardown. Target singleton independently bound; concrete type unknown.
struct Child {virtual ~Child();};extern Child* DAT_1459dafb8;
void FUN_1405d4b30(){delete DAT_1459dafb8;DAT_1459dafb8=0;}
}   // namespace f4m_1405d4b30
