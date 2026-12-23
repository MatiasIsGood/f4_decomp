// src/f4staging/f4blk_140520000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140524370
namespace f4m_140524370 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);

    static bool DumpModelMap(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                             TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                             unsigned int& auiOffset);
};

int BSsprintf(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

class NiBinaryStream
{
public:
    NiBinaryStream();
    virtual ~NiBinaryStream();

    size_t PutS(const char* apString);

protected:
    uint64_t m_uiAbsoluteCurrentPos;
};

class BSSystemFile
{
public:
    enum ErrorCode
    {
        EC_NONE = 0
    };

    enum AccessMode
    {
        AM_READ = 0,
        AM_WRITE = 1
    };

    enum OpenMode
    {
        OM_OPEN_EXISTING = 0,
        OM_OPEN_ALWAYS = 1,
        OM_CREATE_ALWAYS = 2
    };

    BSSystemFile(const char* apPath, AccessMode aeAccessMode, OpenMode aeOpenMode, bool abSynchronous, size_t auiBufferSize,
                 bool abNoCache);
    ~BSSystemFile();

    ErrorCode Write(const void* apBuffer, size_t auiSize, size_t& auiWritten)
    {
        ErrorCode eErrorCode = DoWrite(apBuffer, auiSize, auiWritten);
        m_uiState = (m_uiState & 0x80000000) | eErrorCode;
        return eErrorCode;
    }

private:
    ErrorCode DoWrite(const void* apBuffer, size_t auiSize, size_t& auiWritten) const;

    unsigned int m_uiState; // the last error code below the top bit, which is a flag
    void* m_hFile;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

private:
    unsigned int m_uiWriterThread;
    volatile unsigned int m_uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;

class ModelLoader
{
public:
    void OutputModelMapContents(NiBinaryStream* apStream, unsigned int auiFlags);
};

class BSFaceGenManager;

namespace BSFaceGenDB
{
    void OutputCaches(NiBinaryStream* apStream);
}

namespace BGSBtrDB
{
    void OutputCache(NiBinaryStream* apStream, unsigned int auiFlags);
}

namespace BGSBtoDB
{
    void OutputCache(NiBinaryStream* apStream, unsigned int auiFlags);
}

extern ModelLoader* DAT_1458cee90;      // the model loader singleton
extern BSFaceGenManager* DAT_1458d0880; // the face generation manager singleton

namespace
{
    // A stream that buffers what is written to it and writes it to a file.
    class OutputInfoStream : public NiBinaryStream
    {
    public:
        OutputInfoStream(const char* apFileName)
            : kFile(apFileName, BSSystemFile::AM_WRITE, BSSystemFile::OM_CREATE_ALWAYS, false, 0, false), uiBufferedBytes(0)
        {
        }

        virtual ~OutputInfoStream() { Flush(); }

        void Flush()
        {
            if (uiBufferedBytes)
            {
                size_t uiWritten = 0;
                kFile.Write(cBuffer, uiBufferedBytes, uiWritten);
                uiBufferedBytes = 0;
            }
        }

        char cBuffer[512];
        BSSystemFile kFile;
        unsigned int uiBufferedBytes;
    };

    // Writes one line per face generation model to a stream.
    class OutputFaceGenModelsToFile
    {
    public:
        OutputFaceGenModelsToFile(NiBinaryStream* apStream) : pStream(apStream) {}

        char cLine[520];
        NiBinaryStream* pStream;
    };
}

void FUN_14053fa00(void* apModelMap, OutputFaceGenModelsToFile& arFunctor);

// src: PC_PDB_2019 0x140524370
bool Script::DumpModelMap(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                          TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                          unsigned int& auiOffset)
{
    char input[512];
    input[0] = '\0';
    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                                         apScriptLocals, input))
        return false;

    char pfileName[260];
    BSsprintf(pfileName, sizeof(pfileName), "ModelDump%s.txt", input);
    OutputInfoStream outfile(pfileName);

    if (DAT_1458cee90)
        DAT_1458cee90->OutputModelMapContents(&outfile, 0);

    OutputFaceGenModelsToFile fileFunctor(&outfile);
    outfile.PutS("BSFaceGenModelMap contents\n");
    {
        // The model map (offset 0x34b8) and the lock that guards it (offset 0x34e0) are not in the shared headers yet.
        BSFaceGenManager* pManager = DAT_1458d0880;
        BSAutoReadLock kLock(*reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<char*>(pManager) + 0x34e0));
        FUN_14053fa00(reinterpret_cast<char*>(pManager) + 0x34b8, fileFunctor);
    }

    outfile.PutS("BSFaceGenDB cache contents:\r\n");
    BSFaceGenDB::OutputCaches(&outfile);
    outfile.PutS("Terrain chunk cache contents:\r\n");
    BGSBtrDB::OutputCache(&outfile, 0);
    outfile.PutS("LOD object block cache contents:\r\n");
    BGSBtoDB::OutputCache(&outfile, 0);
    return true;
}
}   // namespace f4m_140524370

// @f4 0x1405245d0
namespace f4m_1405245d0 {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
  const char *QString() const throw();
  unsigned int QLength() const throw();
};

class TESForm {
public:
  virtual void v00();
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual void v05();
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void v09();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual const char *GetFormEditorID() const;
  char formData[0x1a - 8];
  unsigned char formType;
};
static inline const char *EditorIDOf(const TESForm *apForm) throw() {
  return apForm->GetFormEditorID();
}
class Actor;
static inline Actor *AsActor(TESForm *p) { return p->formType == 0x41 ? (Actor *)p : 0; }
class TESIdleForm;
class BGSAction : public TESForm {};
class TESObjectREFR : public TESForm {};
class Actor : public TESObjectREFR {};
class ScriptLocals;
struct SCRIPT_PARAMETER;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 0 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(unsigned value) : u(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};
extern ConsoleLog *DAT_1458e0ae0;
static inline ConsoleLog *GetConsole() { return DAT_1458e0ae0; }

namespace BGSAnimationSystemUtils {
bool RunActionOnActor(Actor &arActor, TESActionData &arActionData,
                      bool abAllowActiveButReleasedRoots) throw();
}

class Script : public TESForm {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *,
                              unsigned int &, TESObjectREFR *, TESObjectREFR *,
                              Script *, ScriptLocals *, ...) throw();
  static bool PerformActionFunction(const SCRIPT_PARAMETER *apParameters,
                                    const char *apCompiledParams,
                                    TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer,
                                    Script *apScript,
                                    ScriptLocals *apScriptLocals,
                                    float &afReturnValue,
                                    unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x1405245d0
bool Script::PerformActionFunction(const SCRIPT_PARAMETER *apParameters,
                                   const char *apCompiledParams,
                                   TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer,
                                   Script *apScript,
                                   ScriptLocals *apScriptLocals,
                                   float &afReturnValue,
                                   unsigned int &auiOffset) {
  BGSAction *paction = 0;
  unsigned uidata = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                       apContainer, apScript, apScriptLocals, &paction,
                       &uidata))
    return false;
  afReturnValue = 0;
  if (paction) {
    TESActionData actionData(ActionInput::Normal, apRefObject, paction, 0,
                             ActionInput::Data(uidata));
    Actor *pActor = apRefObject ? AsActor(apRefObject) : 0;
    if (pActor &&
        BGSAnimationSystemUtils::RunActionOnActor(*pActor, actionData, false)) {
      const char *pEvent = actionData.AnimEvent.QString();
      GetConsole()->PrintLine("Action '%s' succeeded with event '%s'",
                              paction->GetFormEditorID(), pEvent);
      afReturnValue = 1.0f;
    } else if (actionData.AnimEvent.QLength()) {
      const char *pEvent = actionData.AnimEvent.QString();
      GetConsole()->PrintLine("Action '%s' failed with event '%s'",
                              paction->GetFormEditorID(), pEvent);
    } else {
      GetConsole()->PrintLine("Action '%s' failed to find an event",
                               paction->GetFormEditorID());
    }
  }
  return true;
}
}   // namespace f4m_1405245d0
