#include "f4_common.h"
#include "MemoryManager.h"
struct FixedString {
  const char *entry;
  void FUN_141b41d40(const char *) throw();
  void FUN_141b41e60();
  const char *FUN_141b41fe0() const;
  explicit FixedString(const char *text) { FUN_141b41d40(text); }
  ~FixedString() { FUN_141b41e60(); }
};
struct BSString {
  BSString() : text(0), length(0), capacity(0) {}
  char *text;
  unsigned short length, capacity;
  void FUN_140044040(const char *, unsigned);
  void FUN_14006e150(const char *);
};
extern void FUN_1400431d0(char *, unsigned, const char *, ...);
extern const char *DAT_143731330;
extern const char *DAT_1437312d0;
struct ActorValueInfo {
  const char *FUN_14069f7f0() const;
};
struct ActorValueOwner {
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const;
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
};
struct Player {
  unsigned char reference[0x58];
  ActorValueOwner values;
  unsigned short FUN_140d79e90() const;
};
extern Player *DAT_145aa4388;
struct Condition {
  Condition *next;
  unsigned char comparisonAndRunOn[16];
  unsigned short function;
  ActorValueInfo *value;
  void *secondParameter;
  unsigned char flags;
  float FUN_14072c440() const;
};
struct Description {
  void FUN_14014faf0(BSString &, void *) const;
};
struct BGSPerk {
  unsigned char form[0x30];
  Description description;
  unsigned char perkData[0x28];
  signed char requiredLevel;
  Condition *conditions;
  void FUN_140571290(BSString &) const;
};
enum { GetBaseAV = 277, GetPermanentAV = 494 };

// src: PC_PDB_2019 0x140571290
void BGSPerk::FUN_140571290(BSString &out) const {
  static const FixedString gray("<font color='#888888'>");
  static const FixedString close("</font>");
  Condition *condition = conditions;
  char level[64] = "";
  char requirement[64] = "";
  out.FUN_140044040("", 0);
  signed char needed = requiredLevel;
  if (needed > 0) {
    if (needed <= DAT_145aa4388->FUN_140d79e90())
      FUN_1400431d0(level, sizeof(level), "%s %d", DAT_143731330,
                    requiredLevel);
    else {
      const char *suffix = close.FUN_141b41fe0();
      signed char displayLevel = requiredLevel;
      FUN_1400431d0(level, sizeof(level), "%s%s %d%s", gray.FUN_141b41fe0(),
                    DAT_143731330, displayLevel, suffix);
    }
  }
  for (; condition; condition = condition->next) {
    if (condition->function != GetBaseAV &&
        condition->function != GetPermanentAV)
      continue;
    unsigned char op = condition->flags >> 5;
    if (static_cast<unsigned char>(op - 2) > 1)
      continue;
    ActorValueInfo *value = condition->value;
    if (!value)
      continue;
    const char *name = value->FUN_14069f7f0();
    if (!name)
      continue;
    bool met = (condition->function == GetBaseAV &&
                DAT_145aa4388->values.GetBaseActorValue(*value) >=
                    condition->FUN_14072c440()) ||
               (condition->function == GetPermanentAV &&
                DAT_145aa4388->values.GetPermanentActorValue(*value) >=
                    condition->FUN_14072c440());
    int amount = static_cast<int>(condition->FUN_14072c440());
    if (met)
      FUN_1400431d0(requirement, sizeof(requirement), "%s %d", name, amount);
    else
      FUN_1400431d0(requirement, sizeof(requirement), "%s%s %d%s",
                    gray.FUN_141b41fe0(), name, amount, close.FUN_141b41fe0());
  }
  if (level[0] || requirement[0]) {
    out.FUN_14006e150(DAT_1437312d0);
    if (level[0]) {
      out.FUN_14006e150(level);
      if (requirement[0])
        out.FUN_14006e150(", ");
    }
    if (requirement[0])
      out.FUN_14006e150(requirement);
    out.FUN_14006e150("\n");
  }
  BSString body;
  description.FUN_14014faf0(body, 0);
  out.FUN_14006e150(body.text ? body.text : "");
  char *allocation = body.text;
  if (allocation) {
    MemoryManager::Instance().Deallocate(allocation, false);
  }
}
