// src/f4staging/f4blk_1409f0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1409f8790
namespace f4m_1409f8790 {
extern "C" char DAT_1438cc980;
extern "C" unsigned int DAT_1438cce00;
void FUN_141b0f450(char *apBuffer, unsigned int *apInitFence);

inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  return *(MemoryManager *)&DAT_1438cc980;
}

class DynamicMemoryManagementPol;

template <class T, int N, class Policy> class BSStringT {
public:
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSStringT() {
    T *pData = pString;
    if (pData)
      GetMemoryManager().Deallocate(pData, false);
  }

  T *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <unsigned int A, unsigned int B> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iHandle(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &arOther)
      : iHandle(arOther.iHandle) {}
  unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class TESObjectREFR;

extern "C" BSUntypedPointerHandle<21, 5> DAT_1438cce04;

class PipboyMapData {
public:
  BSPointerHandle<TESObjectREFR> GetTravelLocationRefr(unsigned int auiMarkerId) const;
};

class PipboyDataManager {
public:
  char pad0[0x7f0];
  PipboyMapData MapData;
};

extern "C" PipboyDataManager *DAT_1458d0af0;

class PlayerCharacter {
public:
  void QueueFastTravel(BSPointerHandle<TESObjectREFR> ahTarget, bool abAllowAutoSave);
};

extern "C" PlayerCharacter *DAT_145aa4388;

class PipboyCommandResult {
public:
  virtual ~PipboyCommandResult();

  static void *operator new(size_t aSize) {
    return GetMemoryManager().Allocate(aSize, 0, false);
  }
  static void operator delete(void *apMemory) {
    GetMemoryManager().Deallocate(apMemory, false);
  }

  const unsigned int uiCommandId;
  const bool bSucceeded;
  const bool bShouldReply;
};

class FastTravelCommandResult : public PipboyCommandResult {
public:
  FastTravelCommandResult(unsigned int auiCommandId, bool abSucceeded,
                          bool abShouldReply, const BSString &arError);
  char pad10[0x18];
};

class PipboyCommand {
public:
  virtual ~PipboyCommand();
  virtual const PipboyCommandResult *DoExecute() = 0;

  unsigned int uiCommandId;
  char padC[0x1c];
};

class FastTravelCommand : public PipboyCommand {
public:
  virtual const PipboyCommandResult *DoExecute();

  unsigned int uiMarkerId;
};

// src: PC_PDB_2019 0x1409f8790
const PipboyCommandResult *FastTravelCommand::DoExecute() {
  BSPointerHandle<TESObjectREFR> locationHandle =
      DAT_1458d0af0->MapData.GetTravelLocationRefr(uiMarkerId);
  if (locationHandle.iHandle != DAT_1438cce04.iHandle)
    DAT_145aa4388->QueueFastTravel(locationHandle, true);
  return new FastTravelCommandResult(uiCommandId, true, true, BSString());
}
}   // namespace f4m_1409f8790

// @f4 0x1409f8910
namespace f4m_1409f8910 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

inline void FreeHeapMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

class BSStringT
{
public:
    BSStringT() : data(0), size(0), capacity(0) {}
    ~BSStringT()
    {
        if (data)
            FreeHeapMemory(data);
    }

    void FUN_140044040(const char* text, uint32_t maxLength);

    char* data;
    uint16_t size;
    uint16_t capacity;
};

extern const char* DAT_14372f050;

bool FUN_140b969b0(uint32_t formID);

class FastTravelCommandResult
{
public:
    FastTravelCommandResult* FUN_1409f8d30(uint32_t commandID, bool succeeded, bool allowed, const BSStringT& message);
};

class CheckHardcoreFastTravelCommand
{
public:
    FastTravelCommandResult* FUN_1409f8910();

    void* vtable;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

FastTravelCommandResult* CheckHardcoreFastTravelCommand::FUN_1409f8910()
{
    BSStringT message;
    bool allowed = FUN_140b969b0(unk28);
    if (!allowed)
        message.FUN_140044040(DAT_14372f050, 0);
    FastTravelCommandResult* result = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(0x28, 0, false);
    if (memory)
        result = static_cast<FastTravelCommandResult*>(memory)->FUN_1409f8d30(unk08, true, allowed, message);
    return result;
}
}   // namespace f4m_1409f8910

// @f4 0x1409f8d30
namespace f4m_1409f8d30 {
// src: PC_PDB_2019 0x1409f8d30
// FastTravelCommandResult::FastTravelCommandResult(unsigned int, bool, bool, const BSStringT<char,-1,...>&)
// (Game/Interface/CompanionApp/Commands/FastTravelCommandResult.cpp).

extern const char DAT_142c4bb83[];   // ""

// src: PC_PDB_2019 (DynamicMemoryManagementPol<T,N>, the string's allocation policy)
template <class T, int N>
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0) { Set(other.c_str()); }

    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }
    bool Set(const T* string, uint64_t maxLength = 0);

    T* pString;         // 00
    uint16_t sLen;      // 08
    uint16_t sMaxLen;   // 0a
};

// src: PC_PDB_2019 (PipboyCommandResult)
class PipboyCommandResult
{
public:
    PipboyCommandResult(unsigned int auiCommandId, bool abSucceeded, bool abHasData);
    virtual ~PipboyCommandResult();

    unsigned int uiCommandId;   // 08
    bool bSucceeded;            // 0c
    bool bHasData;              // 0d
};

// src: PC_PDB_2019 (FastTravelCommandResult)
class FastTravelCommandResult : public PipboyCommandResult
{
public:
    FastTravelCommandResult(unsigned int auiCommandId, bool abSucceeded, bool abFastTravelAllowed,
                            const BSStringT<char, -1, DynamicMemoryManagementPol>& arFailureMessage);

    bool bFastTravelAllowed;                                         // 10
    BSStringT<char, -1, DynamicMemoryManagementPol> FailureMessage;  // 18
};

FastTravelCommandResult::FastTravelCommandResult(unsigned int auiCommandId, bool abSucceeded,
                                                 bool abFastTravelAllowed,
                                                 const BSStringT<char, -1, DynamicMemoryManagementPol>& arFailureMessage)
    : PipboyCommandResult(auiCommandId, abSucceeded, true), bFastTravelAllowed(abFastTravelAllowed),
      FailureMessage(arFailureMessage)
{
}
}   // namespace f4m_1409f8d30
