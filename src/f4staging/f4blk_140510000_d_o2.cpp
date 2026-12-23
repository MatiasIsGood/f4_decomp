// src/f4staging/f4blk_140510000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x14051d020
namespace f4m_14051d020 {
// src: PC_PDB_2019 TESForm (the members this function uses)
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual const char* Unk1d0();

    uint32_t GetFormID() const { return iFormID; }

    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

// Whether script and condition functions print their results to the console (per thread).
extern __declspec(thread) bool DAT_146a8c830;

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    // Script::GetNumericIDFromFloat.  src: PC_PDB_2019 0x1404e4400
    static void FUN_1404e4400(uint32_t& aiID, const float& adVal);
    static bool GetSelectedRefFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14051d020
bool Script::GetSelectedRefFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    uint32_t uiID = apRefObject ? apRefObject->GetFormID() : 0;
    FUN_1404e4400(uiID, afReturnValue);
    if (DAT_146a8c830) {
        ConsoleLog::GetSingleton()->PrintLine("GetSelectedRef: %s (%08X)", apRefObject ? apRefObject->Unk1d0() : "None", apRefObject ? apRefObject->GetFormID() : 0);
    }
    return true;
}
}   // namespace f4m_14051d020

// @f4 0x14051d0c0
namespace f4m_14051d0c0 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t GetRefCount() const { return refCount & 0x3ff; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class HandleManager;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& other) const { return bits == other.bits; }

private:
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle == other.handle; }

private:
    Handle handle;
};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T*);
    static BSPointerHandle<T> GetHandle(T* ref);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Find(const T& value) const {
        uint32_t result = static_cast<uint32_t>(-1);
        for (uint32_t i = 0; i < size && result == static_cast<uint32_t>(-1); ++i) {
            if (static_cast<const T*>(this->data)[i] == value)
                result = i;
        }
        return result;
    }
};

extern ObjectRefHandle DAT_1438cce04;
extern BSTArray<ObjectRefHandle> DAT_1459da0c0;

template <> inline ObjectRefHandle BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(TESObjectREFR* ref) {
    if (ref && !ref->GetRefCount())
        return DAT_1438cce04;
    const ObjectRefHandle created = CreateHandle(ref);
    return created;
}

struct SCRIPT_PARAMETER;
class ScriptLocals;
class Script : public TESForm {
public:
    static bool IsLastRefFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                                  Script*, ScriptLocals*, float&, unsigned int&);
};

// src: PC_PDB_2019 0x14051d0c0
bool Script::IsLastRefFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR* ref, TESObjectREFR*,
                               Script*, ScriptLocals*, float& result, unsigned int&) {
    typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> Handles;
    const bool found = DAT_1459da0c0.Find(Handles::GetHandle(ref)) != UINT32_MAX;
    result = static_cast<float>(found);
    return true;
}
}   // namespace f4m_14051d0c0

// @f4 0x14051d140
namespace f4m_14051d140 {
// Always true (a trivial override).
bool FUN_14051d140()
{
    return true;
}
}   // namespace f4m_14051d140

// @f4 0x14051d150
namespace f4m_14051d150 {
// Always true (a trivial override).
bool FUN_14051d150()
{
    return true;
}
}   // namespace f4m_14051d150

// @f4 0x14051d160
namespace f4m_14051d160 {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptEventList;

struct DisplayOffset
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    float horizontal;
    float vertical;
};

struct DisplayController
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    bool centered;
};

struct DisplayContext
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t unidentified58;
    uint64_t unidentified60;
    uint64_t unidentified68;
    DisplayController* controller;
};

struct DisplayManager
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t unidentified58;
    uint64_t unidentified60;
    uint64_t unidentified68;
    uint64_t unidentified70;
    uint64_t unidentified78;
    uint64_t unidentified80;
    uint64_t unidentified88;
    uint64_t unidentified90;
    DisplayContext* context;
};

extern DisplayManager* DAT_145aa4288;
extern bool DAT_1459db8a0;

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* offset, ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, ...);
DisplayOffset* FUN_140644a20(DisplayController* controller);

bool FUN_14051d160(const ScriptParameter* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, double* result, uint32_t* offset)
{
    int32_t vertical;
    int32_t horizontal;
    horizontal = 0;
    vertical = 0;
    if (!FUN_1404e37d0(parameters, bytecode, offset, subject, owner, script, events,
        &horizontal, &vertical))
    {
        return false;
    }

    DisplayOffset* displayOffset = FUN_140644a20(DAT_145aa4288->context->controller);
    if (displayOffset)
    {
        const bool centered = horizontal == 0 && vertical == 0;
        DAT_1459db8a0 = !centered;
        DAT_145aa4288->context->controller->centered = centered;
        const float x = static_cast<float>(horizontal);
        const float y = static_cast<float>(vertical);
        displayOffset->horizontal = x;
        displayOffset->vertical = y;
    }
    return true;
}
}   // namespace f4m_14051d160

// @f4 0x14051d3a0
namespace f4m_14051d3a0 {
// Always true (a trivial override).
bool FUN_14051d3a0()
{
    return true;
}
}   // namespace f4m_14051d3a0

// @f4 0x14051d3b0
namespace f4m_14051d3b0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetForceWetness" (short name "SFW", help "float, set force wetness"), opcode 0x14d; this is the command's execute function.
// Reads its wetness argument; this build does nothing further with it.
bool FUN_14051d3b0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    float wetness;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &wetness)) {
        return false;
    }
    return true;
}
}   // namespace f4m_14051d3b0

// @f4 0x14051d400
namespace f4m_14051d400 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: Sky (only the debug weather overrides are used here)
struct Sky {
    uint8_t pad000[0x2f8];
    float m_wetnessLevel;               // 2f8
    float m_rainLevel;                  // 2fc
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern Sky* DAT_146721b70;                          // the sky singleton
extern bool DAT_1438c79a8;                          // wetness rendering enabled

// src: string in the executable (console command table: SetWetnessLevel)
bool Cmd_SetWetnessLevel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float wetness;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &wetness))
        return false;
    DAT_146721b70->m_wetnessLevel = DAT_1438c79a8 ? wetness : 0.0f;
    return true;
}
}   // namespace f4m_14051d400

// @f4 0x14051d480
namespace f4m_14051d480 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: Sky (only the debug weather overrides are used here)
struct Sky {
    uint8_t pad000[0x2f8];
    float m_wetnessLevel;               // 2f8
    float m_rainLevel;                  // 2fc
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern Sky* DAT_146721b70;                          // the sky singleton

// src: string in the executable (console command table: SetRainLevel)
bool Cmd_SetRainLevel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float rain;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &rain))
        return false;
    DAT_146721b70->m_rainLevel = rain;
    return true;
}
}   // namespace f4m_14051d480

// @f4 0x14051d4f0
namespace f4m_14051d4f0 {
// Always true (a trivial override).
bool FUN_14051d4f0()
{
    return true;
}
}   // namespace f4m_14051d4f0

// @f4 0x14051da70
namespace f4m_14051da70 {
// Always true (a trivial override).
bool FUN_14051da70()
{
    return true;
}
}   // namespace f4m_14051da70

// @f4 0x14051da80
namespace f4m_14051da80 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (ActorKnowledge)
class ActorKnowledge
{
public:
    void ClearDetectionState() throw();
};

// An actor's knowledge entry of its process.
struct KnowledgeEntry
{
    unsigned int hActor;
    ActorKnowledge* pKnowledge;
};

// src: PC_PDB_2019 (AIProcess, 232 bytes)
class AIProcess
{
public:
    BSReadWriteLock* FUN_140e4ba40() const throw();                       // AIProcess::QKnowledgeArray (its lock)
    const BSTArray<KnowledgeEntry>* FUN_140e4ba60() const throw();        // AIProcess::QKnowledgeArray

    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
};

// src: PC_PDB_2019 (Actor: the current process at 0x300)
class Actor
{
public:
    char cData[0x300];
    AIProcess* pCurrentProcess;   // 0x300
};

// Clears the detection state of every high process actor.  src: PC_PDB_2019 (ClearDetectionStatesFunctor)
struct ClearDetectionStatesFunctor
{
};

// src: PC_PDB_2019 (ProcessLists: the run-detection switch at 0x30)
class ProcessLists
{
public:
    template <class F>
    void ForHighProcessArray(F& arFunctor) const throw();

    char cData[0x30];
    bool bRunDetection;   // 0x30
};

// src: PC_PDB_2019 (ConsoleLog)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...) throw();
};

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool ToggleAiDetection(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

extern __declspec(thread) bool DAT_146a8c830;   // the console's condition output is on
extern ConsoleLog* DAT_1458e0ae0;               // the console log
extern ProcessLists* DAT_1458cee98;             // the process lists
extern Actor* DAT_145aa4388;                    // the player
extern const char DAT_142c9d990[];              // "AI Detection is  %s"
extern const char DAT_142c9a4a0[];              // "On"
extern const char DAT_142c9a4a4[];              // "Off"

// Turns AI detection on or off; turning it off clears every detection state, the player's own knowledge included.
// src: PC_PDB_2019 0x14051da80
bool Script::ToggleAiDetection(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    DAT_1458cee98->bRunDetection = !DAT_1458cee98->bRunDetection;
    if (!DAT_1458cee98->bRunDetection)
    {
        ClearDetectionStatesFunctor kFunctor;
        DAT_1458cee98->ForHighProcessArray(kFunctor);

        AIProcess* pProcess = DAT_145aa4388->pCurrentProcess;
        if (pProcess->pHigh)
        {
            BSAutoReadLock kLock(*pProcess->FUN_140e4ba40());
            const BSTArray<KnowledgeEntry>* pKnowledge = pProcess->FUN_140e4ba60();
            for (BSTArray<KnowledgeEntry>::const_iterator it = pKnowledge->begin(), itEnd = pKnowledge->end(); it != itEnd; ++it)
                (*it).pKnowledge->ClearDetectionState();
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine(DAT_142c9d990, DAT_1458cee98->bRunDetection ? DAT_142c9a4a0 : DAT_142c9a4a4);
    return true;
}
}   // namespace f4m_14051da80

// @f4 0x14051dba0
namespace f4m_14051dba0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;

class TESForm {
public:
  virtual ~TESForm();
};
class TESObjectREFR : public TESForm {
public:
  const char *GetBaseFullName() const throw();
};
class Actor : public TESObjectREFR {
public:
  char pad[0x2d0 - 8];
  unsigned int uiBoolBits;
  bool QProcessMe() const throw() { return (uiBoolBits >> 1) & 1; }
  void SetProcessMe(bool abFlags, bool abStopVoice) throw();
  void StopMoving(float afDecelerationMult) throw();
};

class ProcessLists {
public:
  char pad[0x214];
  bool bProcessAI;
  void ToggleAI() throw();
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};

extern ProcessLists *DAT_1458cee98;
extern ConsoleLog *DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
static inline ConsoleLog *GetConsole() { return DAT_1458e0ae0; }

class Script : public TESForm {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &, TESObjectREFR *,
                              TESObjectREFR *, Script *, ScriptLocals *, ...) throw();
  static bool ToggleAI(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                       TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                       ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x14051dba0
bool Script::ToggleAI(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                      TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                      ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
  Actor *pActor = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, &pActor))
    return false;
  if (!pActor)
    pActor = dynamic_cast<Actor *>(apRefObject);
  if (pActor) {
    pActor->SetProcessMe(!pActor->QProcessMe(), false);
    pActor->StopMoving(1.0f);
    if (DAT_146a8c830)
      GetConsole()->PrintLine("%s processing is  %s", pActor->GetBaseFullName(),
                               pActor->QProcessMe() ? "On" : "Off");
  } else {
    DAT_1458cee98->ToggleAI();
    if (DAT_146a8c830)
      GetConsole()->PrintLine("All AI Processing is  %s", DAT_1458cee98->bProcessAI ? "On" : "Off");
  }
  return true;
}
}   // namespace f4m_14051dba0

// @f4 0x14051dd40
namespace f4m_14051dd40 {
struct MovementProc { char pad[0x215]; char flag; };
extern MovementProc* DAT_1458cee98;
extern void* DAT_1458e0ae0;
extern const char DAT_142c9a4a0[];
extern const char DAT_142c9a4a4[];
extern const char DAT_142c9d9c8[];
extern __declspec(thread) char DAT_146a8c830;

void FUN_140f07110(MovementProc* p) throw();
void FUN_141262e90(void* console, const char* fmt, const char* arg) throw();

bool FUN_14051dd40()
{
    FUN_140f07110(DAT_1458cee98);
    if (DAT_146a8c830) {
        const char* s = DAT_1458cee98->flag ? DAT_142c9a4a0 : DAT_142c9a4a4;
        FUN_141262e90(DAT_1458e0ae0, DAT_142c9d9c8, s);
    }
    return true;
}
}   // namespace f4m_14051dd40

// @f4 0x14051ddb0
namespace f4m_14051ddb0 {
uint64_t FUN_140f07130(uint64_t);
uint64_t FUN_141262e90(uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458cee98;
extern __declspec(thread) uint8_t DAT_146a8c830;
extern unsigned char DAT_142c9a4a0[];
extern unsigned char DAT_142c9a4a4[];
extern unsigned char DAT_142c9d9e8[];
extern uint64_t DAT_1458e0ae0;

uint8_t FUN_14051ddb0()
{
    const uint64_t value41 = DAT_1458cee98;
    FUN_140f07130(value41);
    const uint8_t value401 = DAT_146a8c830;
    if (!(value401 == 0)) {
        const uint64_t value461 = DAT_1458cee98;
        const uint8_t value671 = *reinterpret_cast<const uint8_t*>(value461 + 0x216);
        const uint64_t value851 = DAT_1458e0ae0;
        FUN_141262e90(value851, reinterpret_cast<uintptr_t>(DAT_142c9d9e8), (value671 != 0) ? reinterpret_cast<uintptr_t>(DAT_142c9a4a0) : reinterpret_cast<uintptr_t>(DAT_142c9a4a4));
    }
    return 1;
}
}   // namespace f4m_14051ddb0

// @f4 0x14051de20
namespace f4m_14051de20 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class Script;
class TESObjectREFR;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// src: PC_PDB_2019 (ExtraDataList::GetHeadTrackTargetExtra)
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetHeadTrackTargetExtra() const throw();
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: its BSHandleRefObject at 0x20, the extra data at 0x100)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    __declspec(noalias) const char* GetBaseFullName() const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData08[0x20 - 8];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0x100 - 0x30];
    ExtraDataList* pExtraList;            // 0x100: spExtraList
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};

__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer

// A reference looked up from its handle, held for the scope.
class ObjectRefPtr : public NiPointer<TESObjectREFR>
{
public:
    explicit ObjectRefPtr(const BSPointerHandle<TESObjectREFR>& ahRef) { FUN_14000ac90(ahRef, *this); }
};

// src: PC_PDB_2019 (ConsoleLog::PrintLine)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...) throw();
};

extern ConsoleLog* DAT_1458e0ae0;                 // the console log
extern __declspec(thread) bool DAT_146a8c830;     // the thread's script runs from the console

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool ShowHeadTrackTarget(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Reports in the console what the actor's head is tracking.
// src: PC_PDB_2019 0x14051de20
bool Script::ShowHeadTrackTarget(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor)
    {
        ObjectRefPtr spTarget(pActor->pExtraList->GetHeadTrackTargetExtra());
        if (DAT_146a8c830)
        {
            if (spTarget)
            {
                ConsoleLog* pLog = DAT_1458e0ae0;
                pLog->PrintLine("%s set to look at %s", pActor->GetBaseFullName(), spTarget->GetBaseFullName());
            }
            else
            {
                ConsoleLog* pLog = DAT_1458e0ae0;
                pLog->PrintLine("%s set to not look at anyone", pActor->GetBaseFullName());
            }
        }
    }
    return true;
}
}   // namespace f4m_14051de20

// @f4 0x14051df50
namespace f4m_14051df50 {
// A reference.  src: RTTI
class TESObjectREFR;
// A console command parameter.  src: modding community (Buffout 4 PDB)
struct SCRIPT_PARAMETER;
// The local variables of a running script.  src: modding community (Buffout 4 PDB)
class ScriptLocals;

// The console's output.  src: modding community (Buffout 4 PDB)
class ConsoleLog {
public:
    // ConsoleLog::PrintLine  // src: modding community (Buffout 4 PDB)
    void FUN_141262e90(const char* format, ...);
};

// The console's output.  src: reasoned
extern ConsoleLog* DAT_1458e0ae0;
// Whether the console prints the results of its commands on this thread.  src: reasoned
extern __declspec(thread) bool DAT_146a8c830;
// The words the console prints for a switch that is on and off.  src: reasoned
extern const char DAT_142c9a4a0[];
extern const char DAT_142c9a4a4[];

// A console script.  src: RTTI
class Script {
public:
    // Script::ToggleHighProcess  // src: modding community (Buffout 4 PDB)
    static bool ToggleHighProcess(SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* thisObject,
                       TESObjectREFR* containingObject, Script* script, ScriptLocals* locals, float& result,
                       uint32_t& offset);
};

// The lists of actors by how much they are processed.  src: modding community (Buffout 4 PDB)
class ProcessLists {
public:
    // ProcessLists::TurnOffMovementinHigh  // src: modding community (Buffout 4 PDB)
    void FUN_140f09430();

    uint8_t pad000[0x32];
    bool runHighProcess;  // src: reasoned (+0x32)
};

// The process lists.  src: reasoned
extern ProcessLists* DAT_1458cee98;

// The console command that turns the AI of the actors in high process on or off.
bool Script::ToggleHighProcess(SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, uint32_t&)
{
    DAT_1458cee98->runHighProcess = !DAT_1458cee98->runHighProcess;
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("AI Processing for actors in high is  %s",
                                     DAT_1458cee98->runHighProcess ? DAT_142c9a4a0 : DAT_142c9a4a4);
    }
    if (!DAT_1458cee98->runHighProcess) {
        DAT_1458cee98->FUN_140f09430();
    }
    return true;
}
}   // namespace f4m_14051df50

// @f4 0x14051dfe0
namespace f4m_14051dfe0 {
extern __declspec(thread) bool DAT_146a8c830;

struct Settings_14051dfe0
{
    char pad0[0x33];
    bool enabled;       // 0x33
};

extern Settings_14051dfe0* DAT_1458cee98;
extern void* DAT_1458e0ae0;
extern const char DAT_142c9a4a0[];
extern const char DAT_142c9a4a4[];

void FUN_141262e90(void* console, const char* format, const char* arg);

bool FUN_14051dfe0()
{
    DAT_1458cee98->enabled = !DAT_1458cee98->enabled;
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "AI Processing for actors in Low is  %s", DAT_1458cee98->enabled ? DAT_142c9a4a0 : DAT_142c9a4a4);
    return true;
}
}   // namespace f4m_14051dfe0
