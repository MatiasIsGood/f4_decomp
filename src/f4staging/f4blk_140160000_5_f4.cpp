// src/f4staging/f4blk_140160000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"

// @f4 0x140165600
namespace f4m_140165600 {
// addr: 0x140165600
// src: PC_PDB_2019 0x140165600 (TESReactionForm::FreeReactionList)
struct GROUP_REACTION_140165600 { static void operator delete(void* p); };
extern __declspec(thread) int32_t DAT_146a8c9c0; // src: reasoned (memory context id)
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(char* mgr, uint32_t* state);
void FUN_141b0f2e0(char* mgr, void* p, bool b);
struct ReactionList_140165600 : BSSimpleList<GROUP_REACTION_140165600*> {
  void FUN_140166560(void* a, void* b);
  ~ReactionList_140165600() { FUN_140166560(0, 0); }
  static void operator delete(void* p);
  void PopHead()
  {
    if (m_pkNext) {
      ReactionList_140165600* node = static_cast<ReactionList_140165600*>(m_pkNext);
      m_pkNext = node->m_pkNext;
      m_item = node->m_item;
      node->m_pkNext = 0;
      delete node;
    } else {
      m_item = 0;
    }
  }
};
struct MemCtxScope_140165600 { int32_t saved; MemCtxScope_140165600(int32_t v) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; } ~MemCtxScope_140165600() { DAT_146a8c9c0 = saved; } }; // src: reasoned
static inline void MemFree(void* p) { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); FUN_141b0f2e0(&DAT_1438cc980, p, false); }
inline void GROUP_REACTION_140165600::operator delete(void* p) { MemFree(p); }
inline void ReactionList_140165600::operator delete(void* p) { MemFree(p); }
class TESReactionForm_140165600 {
public:
  void* vt0; ReactionList_140165600 m_reactionList; uint8_t m_cGroupFormType;
  void FUN_140165600();
};
void TESReactionForm_140165600::FUN_140165600()
{
  MemCtxScope_140165600 scope(0x62);
  while (m_reactionList.m_item) {
    delete m_reactionList.m_item;
    m_reactionList.PopHead();
  }
}
}   // namespace f4m_140165600

// @f4 0x140165850
namespace f4m_140165850 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern void FUN_140003110(void *apPtr);
extern void FUN_140166430(void *self, struct GROUP_REACTION *const &item, void *apDeallocateFn, void *apArg);

struct MemoryContext {
  unsigned int previous;
  explicit MemoryContext(unsigned int id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class TESForm;
struct GROUP_REACTION {
  TESForm *pForm;
  int iReaction;
  int iFightReaction;
  static void *operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
  static void operator delete(void *p) { FUN_140003110(p); }
};
typedef BSSimpleList<GROUP_REACTION *> ReactionList;
struct ReactionNode : ReactionList {
  static void *operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
  explicit ReactionNode(GROUP_REACTION *item) {
    m_item = item;
    m_pkNext = 0;
  }
};

class TESReactionForm {
public:
  virtual ~TESReactionForm();
  ReactionList m_reactionList;
  unsigned char m_cGroupFormType;
  void SetReaction(TESForm *apForm, int aiReaction);
};

// src: PC_PDB_2019 0x140165850
void TESReactionForm::SetReaction(TESForm *apForm, int aiReaction) {
  MemoryContext scope(0x62);
  if (!apForm)
    return;
  for (ReactionList *iter = &m_reactionList; iter && iter->m_item; iter = iter->m_pkNext) {
    GROUP_REACTION *fr = iter->m_item;
    if (fr->pForm == apForm) {
      GROUP_REACTION *old = fr;
      if (aiReaction == 0 && fr->iFightReaction == 0) {
        FUN_140166430(&m_reactionList, fr, 0, 0);
        delete old;
      } else {
        fr->iReaction = aiReaction;
      }
      return;
    }
  }
  if (aiReaction) {
    GROUP_REACTION *fr = new GROUP_REACTION;
    fr->pForm = apForm;
    fr->iReaction = aiReaction;
    ReactionList *tail = &m_reactionList;
    while (tail->m_pkNext)
      tail = tail->m_pkNext;
    if (tail->m_item)
      tail->m_pkNext = new ReactionNode(fr);
    else
      tail->m_item = fr;
  }
}
}   // namespace f4m_140165850
