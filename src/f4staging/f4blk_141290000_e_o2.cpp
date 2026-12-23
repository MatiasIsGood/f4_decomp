// src/f4staging/f4blk_141290000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14129ea50
namespace f4m_14129ea50 {
// src: RTTI / symbols in the executable
extern "C" void FUN_141c136f0(void* self, float phase, bool immediate);
extern "C" void FUN_141ba3be0(void* target, const void* request);
extern const float DAT_1438087d8;

struct Seq
{
    char   pad[0x48];
    float  start;
    float  end;
};
struct Forwarder
{
    char   pad[0x20];
    void*  target;
};
struct Menu
{
    char       pad[0x130];
    Seq*       seq;
    char       pad2[0x168 - 0x138];
    Forwarder* forwarder;
};
struct Request
{
    float    f00;
    uint64_t f08;
    uint64_t f10;
    uint32_t f18;
};

void FUN_14129ea50(Menu* self, float angle)
{
    if (!self->forwarder || !self->forwarder->target)
        return;
    Seq* seq = self->seq;
    Request req;
    *(float*)((char*)&req + 0x00) = 0.0f;
    *(uint64_t*)((char*)&req + 0x08) = 0;
    *(uint64_t*)((char*)&req + 0x10) = 1;
    *(uint32_t*)((char*)&req + 0x18) = 0;
    if (!seq)
        return;
    float ratio = angle / DAT_1438087d8;
    float phase = (seq->end - seq->start) * ratio + seq->start;
    FUN_141c136f0(seq, phase, false);
    FUN_141ba3be0(self->forwarder->target, &req);
}
}   // namespace f4m_14129ea50

// @f4 0x14129eb90
namespace f4m_14129eb90 {
extern SettingT<GameSettingCollection> sLockpickingCaught;

class TESForm {
public:
  char formState[0x1a];
  unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESObjectCELL {
public:
  TESForm *GetOwner() const throw();
};
class DoorTeleportData {
public:
  TESObjectCELL *GetTeleportCell() throw();
};
class TESObjectREFR : public TESForm {
public:
  TESForm *GetOwner() const throw();
  DoorTeleportData *GetTeleport() const throw();
  char refState[0xe0 - sizeof(TESForm)];
  TESBoundObject *pObjectReference;
};
struct PrisonData {
  char pad[0xa0];
  unsigned short usCount;
};
class Actor : public TESObjectREFR {
public:
  void TrespassAlarm(TESObjectREFR *apRef, TESForm *apOwnership, int aiCrime) throw();
};
class PlayerCharacter : public Actor {
public:
  void SetEscaping(bool abFlag, bool abEscaped) throw();
  char playerState[0xa28 - sizeof(Actor)];
  PrisonData *pPrison;
};
class ProcessLists {
public:
  int RequestHighestDetectionLevelAgainstActor(Actor *apActor, unsigned int &aruiLOSCount) throw();
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT : int { kLockpickingCrimeChance = 0x56 };
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...) throw();
};
namespace BSRandom {
float Float0To1() throw();
}
namespace SendHUDMessage {
void ShowHUDMessage(const char *apcMessageA, const char *apcSoundA, bool abThrottle, bool abWarning) throw();
}
int FormatTextBuffer(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...) throw();

extern TESObjectREFR *DAT_145adbeb8;
extern PlayerCharacter *DAT_145aa4388;
extern ProcessLists *DAT_1458cee98;

class LockpickingMenu {
public:
  char menuState[0x1b5];
  bool bCrimeDetected;

protected:
  bool CheckForLockpickingCrime();
};

// src: PC_PDB_2019 0x14129eb90
bool LockpickingMenu::CheckForLockpickingCrime() {
  TESForm *pOwner = DAT_145adbeb8->GetOwner();
  if (!pOwner && DAT_145adbeb8->pObjectReference->formType == 0x20) {
    DoorTeleportData *pTeleport = DAT_145adbeb8->GetTeleport();
    if (pTeleport) {
      TESObjectCELL *pCell = pTeleport->GetTeleportCell();
      if (pCell)
        pOwner = pCell->GetOwner();
    }
  }
  if (pOwner) {
    unsigned int uiLOSCount = 1;
    if (pOwner && DAT_1458cee98->RequestHighestDetectionLevelAgainstActor(DAT_145aa4388, uiLOSCount) > 0) {
      float fchance = 1.0f;
      BGSObjectInstance lockInstance(DAT_145adbeb8, 0);
      BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kLockpickingCrimeChance, DAT_145aa4388, &lockInstance, &fchance);
      if (!(BSRandom::Float0To1() >= fchance)) {
        PlayerCharacter *pPlayer = DAT_145aa4388;
        if (pPlayer->pPrison && pPlayer->pPrison->usCount > 0) {
          pPlayer->SetEscaping(true, false);
        } else {
          pPlayer->TrespassAlarm(DAT_145adbeb8, pOwner, -1);
          char strTemp[260];
          FormatTextBuffer(strTemp, 260, "%s", sLockpickingCaught.uValue.str);
          SendHUDMessage::ShowHUDMessage(strTemp, 0, true, true);
        }
        bCrimeDetected = true;
      }
    }
  }
  return bCrimeDetected;
}
}   // namespace f4m_14129eb90

// @f4 0x14129ed50
namespace f4m_14129ed50 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145adbf88;
extern EventSource DAT_145adbf30;
void FUN_142bf4150();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_14129ed50()
{
	if (!(DAT_145adbf88 & 1))
	{
		DAT_145adbf88 |= 1;
		DAT_145adbf30.kLock.owningThread = 0;
		DAT_145adbf30.kLock.lockCount = 0;
		(void)DAT_145adbf30.kLock;
		InitArray(&DAT_145adbf30.kSinks);
		InitArray(&DAT_145adbf30.kPendingRegister);
		InitArray(&DAT_145adbf30.kPendingUnregister);
		DAT_145adbf30.ucNotifying = 0;
		FUN_142936bcc(FUN_142bf4150);
	}
	return &DAT_145adbf30;
}
}   // namespace f4m_14129ed50

// @f4 0x14129edf0
namespace f4m_14129edf0 {
// An empty tag object.
struct Tag14129edf0 {
};
// Get the target.
void* FUN_14129ed50();
void FUN_14129f6e0(void* target, const Tag14129edf0& tag);

void FUN_14129edf0()
{
    FUN_14129f6e0(FUN_14129ed50(), Tag14129edf0());
}
}   // namespace f4m_14129edf0

// @f4 0x14129ee30
namespace f4m_14129ee30 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14129ee30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14129ee30

// @f4 0x14129eeb0
namespace f4m_14129eeb0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14129eeb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14129eeb0

// @f4 0x14129ef60
namespace f4m_14129ef60 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14129ef60 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14129ef60 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14129ef60* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry14129ef60* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14129ef60(void* context, Entry14129ef60** item)
{
    EntryManager14129ef60* manager = DAT_1438ccfd0;
    Entry14129ef60* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14129ef60

// @f4 0x14129efb0
namespace f4m_14129efb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14129efb0(ManagedObject* const& object)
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
}   // namespace f4m_14129efb0
