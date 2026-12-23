// src/f4staging/f4blk_140d60000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d66070
namespace f4m_140d66070 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d66070(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d66070

// @f4 0x140d660f0
namespace f4m_140d660f0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d660f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d660f0

// @f4 0x140d66170
namespace f4m_140d66170 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d66170(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d66170

// @f4 0x140d66200
namespace f4m_140d66200 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d66200(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d66200

// @f4 0x140d66220
namespace f4m_140d66220 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d66220(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d66220

// @f4 0x140d66270
namespace f4m_140d66270 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d66270(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d66270

// @f4 0x140d662c0
namespace f4m_140d662c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d662c0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d662c0

// @f4 0x140d66340
namespace f4m_140d66340 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d66340(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d66340

// @f4 0x140d66390
namespace f4m_140d66390 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d66390(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d66390

// @f4 0x140d66430
namespace f4m_140d66430 {
class BGSKeyword;
class BSFixedString;

class BGSDefaultObjectManager {
public:
    char pad0[0x840];
    BGSKeyword* pKillKeywordC;
    char pad1[0x850 - 0x848];
    BGSKeyword* pKillKeywordD;
};

BGSDefaultObjectManager& FUN_14006b2a0() throw();
int FUN_1401e1320(const BSFixedString& arStat, bool abIncrement) throw();

extern "C" {
extern BGSKeyword* DAT_1459db2a0;
extern BGSKeyword* DAT_1459db2d8;
extern BGSKeyword* DAT_1459db310;
extern BSFixedString DAT_1458df2d0;
extern BSFixedString DAT_1458df2d8;
extern BSFixedString DAT_1458df2f0;
extern BSFixedString DAT_1458df2f8;
extern BSFixedString DAT_1458df300;
}

// The handler type lives in an anonymous namespace, so its name cannot be spelled here.
struct ActorKillToMiscStatHandler {
    void* pActor;
    bool bHandled;

    __forceinline void Handle(const BSFixedString& arStat) throw()
    {
        FUN_1401e1320(arStat, true);
        bHandled = true;
    }

    __forceinline void operator()(BGSKeyword* apKeyword) throw()
    {
        BGSKeyword* pKeywordB = DAT_1459db2a0;
        BGSKeyword* pKeywordC = FUN_14006b2a0().pKillKeywordC;
        BGSKeyword* pKeywordD = FUN_14006b2a0().pKillKeywordD;
        if (apKeyword == DAT_1459db2d8)
            Handle(DAT_1458df2f8);
        else if (apKeyword == pKeywordB)
            Handle(DAT_1458df2d0);
        else if (apKeyword == pKeywordC)
            Handle(DAT_1458df2d8);
        else if (apKeyword == pKeywordD)
            Handle(DAT_1458df2f0);
        else if (apKeyword == DAT_1459db310)
            Handle(DAT_1458df300);
    }
};

class BGSKeywordForm {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual BGSKeyword* GetDefaultKeyword() const throw();
    char pad[0x8];
    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
    void ForEachKeyword(ActorKillToMiscStatHandler& arFunc) const throw();
};

// FUN_140d66430 stands for BGSKeywordForm::ForEachKeyword<(anonymous namespace)::ActorKillToMiscStatHandler>; the handler type cannot be spelled.
void FUN_140d66430(const BGSKeywordForm* apForm, ActorKillToMiscStatHandler& arFunc) throw()
{
    for (unsigned int i = 0; i < apForm->uiNumKeywords; ++i)
        arFunc(apForm->pKeywordsA[i]);
    BGSKeyword* pDefault = apForm->GetDefaultKeyword();
    if (pDefault)
        arFunc(pDefault);
}
}   // namespace f4m_140d66430

// @f4 0x140d66f90
namespace f4m_140d66f90 {
class TESFile;
struct TESFileContainer
{
    TESFile** files;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSKeyword : public TESForm {};
class BGSDefaultObjectManager : public TESForm
{
public:
    TESForm* objects[394]; // Default form table cleared by ClearAllData.
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BSFixedString;
namespace MiscStatManager
{
    int Increment(const BSFixedString&, bool);
}
namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace ActorKill { struct Event; }
template <class Event> class BSTEventSource;
enum BSEventNotifyControl { kContinue = 0, kStop = 1 };
template <class Event> class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

extern BGSKeyword* DAT_1459db2a0;
extern BGSKeyword* DAT_1459db2d8;
extern BGSKeyword* DAT_1459db310;
extern BSFixedString DAT_1458df2f8;
extern BSFixedString DAT_1458df2d0;
extern BSFixedString DAT_1458df2d8;
extern BSFixedString DAT_1458df2f0;
extern BSFixedString DAT_1458df300;

namespace {
struct ActorKillToMiscStatHandler : public BSTEventSink<ActorKill::Event>
{
    virtual ~ActorKillToMiscStatHandler();
    virtual BSEventNotifyControl ProcessEvent(const ActorKill::Event& arEvent, BSTEventSource<ActorKill::Event>* apSource);
    BSContainer::ForEachResult operator()(const BGSKeyword* apKeyword);
    // Reasoned name: ProcessEvent clears it, runs this functor over the keywords, and counts a fallback stat if it
    // stays false.
    bool bStatIncremented;
};

// src: PC_PDB_2019 0x140d66f90
BSContainer::ForEachResult ActorKillToMiscStatHandler::operator()(const BGSKeyword* apKeyword)
{
    const BGSKeyword* first = DAT_1459db2a0;
    const TESForm* second = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[260];
    const TESForm* third = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[262];

    if (apKeyword == DAT_1459db2d8)
    {
        MiscStatManager::Increment(DAT_1458df2f8, true);
        bStatIncremented = true;
    }
    else if (apKeyword == first)
    {
        MiscStatManager::Increment(DAT_1458df2d0, true);
        bStatIncremented = true;
    }
    else if (apKeyword == second)
    {
        MiscStatManager::Increment(DAT_1458df2d8, true);
        bStatIncremented = true;
    }
    else if (apKeyword == third)
    {
        MiscStatManager::Increment(DAT_1458df2f0, true);
        bStatIncremented = true;
    }
    else if (apKeyword == DAT_1459db310)
    {
        MiscStatManager::Increment(DAT_1458df300, true);
        bStatIncremented = true;
    }
    return BSContainer::kContinue;
}
}
}   // namespace f4m_140d66f90
