// src/f4staging/f4blk_140c30000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"

// @f4 0x140c35000
namespace f4m_140c35000 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c35000(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c35000

// @f4 0x140c35050
namespace f4m_140c35050 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c35050(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c35050

// @f4 0x140c350a0
namespace f4m_140c350a0 {
// addr: 0x140c350a0
// src: reasoned constructor of the pipboy quest data group (class layout and vtables from the symbol map)

extern void FUN_140c05010(void* self, void* arThrottleManager, void* arValue);
extern void* DAT_142d2bec8[];
extern void* DAT_142d2bef0[];
extern void* DAT_142d2bf08[];
extern char DAT_143785ae0[];

struct PipboyDataGroup_140c350a0
{
    PipboyDataGroup_140c350a0(void* arThrottleManager, void* arValue, void** apVtable)
    {
        FUN_140c05010(this, arThrottleManager, arValue);
        vftable = apVtable;
    }
    void* vftable;
    uint8_t pad08[0x90];
};

struct ObjectiveMap_140c350a0
{
    ObjectiveMap_140c350a0() : uiSize(0), uiFree(0), uiAvail(0), pSentinel(DAT_143785ae0), pEntries(0) {}

    uint8_t pad00[0xc];
    uint32_t uiSize;     // 0C
    uint32_t uiFree;     // 10
    uint32_t uiAvail;    // 14
    void* pSentinel;     // 18
    uint8_t pad20[0x8];
    void* pEntries;      // 28
};

struct PipboyQuestData_140c350a0 : public PipboyDataGroup_140c350a0
{
    PipboyQuestData_140c350a0(void* arThrottleManager, void* arQuestArray);

    void* vftablePlayerQuestEventSink;        // 98
    void* vftableQuestEventSink;              // A0
    unsigned int uiSortIndex;                 // A8
    void* pQuestArray;                        // B0
    ObjectiveMap_140c350a0 ObjectivesByQuest; // B8
};

PipboyQuestData_140c350a0::PipboyQuestData_140c350a0(void* arThrottleManager, void* arQuestArray)
    : PipboyDataGroup_140c350a0(arThrottleManager, arQuestArray, DAT_142d2bec8), vftablePlayerQuestEventSink(DAT_142d2bef0), vftableQuestEventSink(DAT_142d2bf08), uiSortIndex(0), pQuestArray(arQuestArray)
{
}
}   // namespace f4m_140c350a0

// @f4 0x140c35300
namespace f4m_140c35300 {
extern "C" void FUN_140c04300(void* self);
extern "C" void FUN_140c38e40(void* self, void* out);
extern "C" void FUN_140c09fc0(void* self, void* out);

struct Cls_140c35300 {
    uint8_t unk00[0xa8];
    uint32_t unk_a8;
    uint8_t unk_ac[4];
    void* unk_b0;
    uint8_t unk_b8[8];
    uint8_t unk_c0[0x20];
    void* unk_e0;
};

struct Sub_140c35300 {
    uint8_t unk00[4];
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Node_140c35300 {
    uint8_t unk00[0x10];
    uint8_t unk10[8];
    void* unk18;
};

extern "C" void FUN_140c35300(Cls_140c35300* self)
{
    FUN_140c04300(self->unk_b0);
    Sub_140c35300* sub = reinterpret_cast<Sub_140c35300*>(reinterpret_cast<uint8_t*>(self) + 0xc0);
    self->unk_a8 = 0xfffffffeU;
    uint8_t out[8];
    FUN_140c38e40(sub, out);
    Node_140c35300* node = static_cast<Node_140c35300*>(sub->unk20);
    if (node != nullptr) {
        uint32_t count = sub->unk04;
        if (count != 0) {
            void* zero = nullptr;
            do {
                --count;
                if (node->unk18 != nullptr) {
                    FUN_140c09fc0(node, &node->unk10);
                    node->unk18 = zero;
                }
                node = reinterpret_cast<Node_140c35300*>(reinterpret_cast<uint8_t*>(node) + 0x20);
            } while (count != 0);
        }
    } else {
        sub->unk04 = 0;
    }
    uint32_t n = sub->unk04;
    sub->unk08 = n;
    sub->unk0c = n;
}
}   // namespace f4m_140c35300

// @f4 0x140c353a0
namespace f4m_140c353a0 {
extern "C" void FUN_140e97340(void* self);
extern "C" void FUN_1405d41c0(void* self);

extern "C" void FUN_140c353a0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* first = (p != nullptr) ? p + 0x98 : (uint8_t*)nullptr;
    FUN_140e97340(first);
    void* second = (p != nullptr) ? p + 0xA0 : (uint8_t*)nullptr;
    FUN_1405d41c0(second);
}
}   // namespace f4m_140c353a0

// @f4 0x140c353f0
namespace f4m_140c353f0 {
struct FUN_140c353f0_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

FUN_140c353f0_Form* FUN_140152c90(uint32_t id); // looks a form up by id

// Reasoned: the form with the id when it is of type 0x50, else NULL.
FUN_140c353f0_Form* FUN_140c353f0(uint32_t id)
{
    FUN_140c353f0_Form* form = FUN_140152c90(id);
    if (form && form->formType == 0x50)
        return form;
    return NULL;
}
}   // namespace f4m_140c353f0

// @f4 0x140c35420
namespace f4m_140c35420 {
class TESQuest : public TESForm {
public:
  unsigned char questState[0xd7];
  unsigned char ucQuestType;
};
class BGSQuestObjective {
public:
  BSFixedString displayText;
  TESQuest *pOwningQuest;
};
class BGSInstancedQuestObjective {
public:
  BGSQuestObjective *pObjective;
  unsigned uiInstanceID;
  bool IsMisc() const {
    TESQuest *quest = pObjective->pOwningQuest;
    return quest && quest->ucQuestType == 6;
  }
};
namespace PlayerCharacterQuestEvent {
struct Event {
  enum Type { Added, Updated, Removed, TargetAdded, TargetRemoved } ChangeType;
  BGSInstancedQuestObjective *pQuestObjective;
};
} // namespace PlayerCharacterQuestEvent
namespace TESQuestEvent {
struct Event;
}
enum BSEventNotifyControl { Continue };
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class PipboyDataGroup {
public:
  virtual ~PipboyDataGroup();
  unsigned char groupData[0x90];
};
class PipboyObject;
class PipboyArray;
template <class T, class U> struct BSTTuple {
  T first;
  U second;
  BSTTuple(T a, U b) : first(a), second(b) {}
  BSTTuple(const BSTTuple &rhs) : first(rhs.first), second(rhs.second) {}
};
typedef BSTTuple<TESQuest *, uint64_t> QuestKey;
extern QuestKey DAT_145a69940;
extern BSFixedString DAT_145a69910;
extern void FUN_140c05110(PipboyDataGroup *);
extern void FUN_140c05130(PipboyDataGroup *);
extern PipboyArray *FUN_140b99210(PipboyObject *, const BSFixedString &);
class QuestMenuUtils {
public:
  static bool IsValidForJournal(const BGSInstancedQuestObjective &);
};
class PipboyQuestData : public PipboyDataGroup,
                        public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                        public BSTEventSink<TESQuestEvent::Event> {
  PipboyObject *GetQuest(const QuestKey &);
  PipboyObject *GetObjective(const BGSInstancedQuestObjective *,
                             PipboyObject *);
  void UpdateObjective(const BGSInstancedQuestObjective &, PipboyObject &);
  void RemoveQuestObjective(const BGSInstancedQuestObjective *, PipboyObject *);
  void AddObjectiveToQuest(const BGSInstancedQuestObjective &, PipboyArray *);
  PipboyObject *GenerateMiscQuest();
  PipboyObject *GenerateStandardQuest(const BGSInstancedQuestObjective *);
  void RemoveQuest(const BGSInstancedQuestObjective *);
  void UpdateQuestTarget(const BGSInstancedQuestObjective *);
  QuestKey GetKey(const BGSInstancedQuestObjective *obj) {
    return obj && obj->IsMisc()
               ? DAT_145a69940
               : QuestKey(obj->pObjective->pOwningQuest, obj->uiInstanceID);
  }

protected:
  virtual BSEventNotifyControl
  ProcessEvent(const PlayerCharacterQuestEvent::Event &,
               BSTEventSource<PlayerCharacterQuestEvent::Event> *);
};

// src: PC_PDB_2019 0x140c35420
BSEventNotifyControl PipboyQuestData::ProcessEvent(
    const PlayerCharacterQuestEvent::Event &arEvent,
    BSTEventSource<PlayerCharacterQuestEvent::Event> *) {
  typedef PlayerCharacterQuestEvent::Event Event;
  FUN_140c05110(this);
  switch (arEvent.ChangeType) {
  case Event::Added:
    if (QuestMenuUtils::IsValidForJournal(*arEvent.pQuestObjective)) {
      QuestKey key = GetKey(arEvent.pQuestObjective);
      PipboyObject *quest = GetQuest(key);
      if (!quest) {
        if (arEvent.pQuestObjective->IsMisc())
          GenerateMiscQuest();
        else
          GenerateStandardQuest(arEvent.pQuestObjective);
      } else
        AddObjectiveToQuest(*arEvent.pQuestObjective,
                            FUN_140b99210(quest, DAT_145a69910));
    }
    break;
  case Event::Updated: {
    QuestKey key = GetKey(arEvent.pQuestObjective);
    PipboyObject *quest = GetQuest(key);
    if (QuestMenuUtils::IsValidForJournal(*arEvent.pQuestObjective)) {
      if (quest) {
        PipboyObject *obj = GetObjective(arEvent.pQuestObjective, quest);
        if (!obj)
          AddObjectiveToQuest(*arEvent.pQuestObjective,
                              FUN_140b99210(quest, DAT_145a69910));
        else
          UpdateObjective(*arEvent.pQuestObjective, *obj);
      } else if (arEvent.pQuestObjective->IsMisc())
        GenerateMiscQuest();
      else
        GenerateStandardQuest(arEvent.pQuestObjective);
    } else if (quest)
      RemoveQuestObjective(arEvent.pQuestObjective, quest);
    break;
  }
  case Event::Removed:
    RemoveQuest(arEvent.pQuestObjective);
    break;
  case Event::TargetAdded:
  case Event::TargetRemoved:
    UpdateQuestTarget(arEvent.pQuestObjective);
    break;
  }
  FUN_140c05130(this);
  return Continue;
}
}   // namespace f4m_140c35420
