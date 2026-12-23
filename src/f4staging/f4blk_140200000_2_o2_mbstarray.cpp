// src/f4staging/f4blk_140200000_2_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"

// @f4 0x140202550
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140202550 {
#define BSTARRAY_SPECIAL_MEMBERS

class ActorValue {
public:
  char values[0x340];
  ActorValueInfo *powerGenerated;
  char otherValues[0x408 - 0x348];
  ActorValueInfo *inputCount;
};
class ActorValueReader {
public:
  virtual ~ActorValueReader();
  virtual float GetActorValue(const ActorValueInfo &) const = 0;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const = 0;
  virtual float GetBaseActorValue(const ActorValueInfo &) const = 0;
};
struct PowerInputArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline PowerInputArray() throw() {}
  void *operator new(size_t bytes) throw() {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  void *FUN_14023d530(unsigned);
};
struct VisitPowerInputs {
  TESObjectREFR *&owner;
  PowerInputArray *&inputs;
  VisitPowerInputs(TESObjectREFR *&refr, PowerInputArray *&array)
      : owner(refr), inputs(array) {}
};
struct InputMap {
  void *storagePolicy;
  unsigned tableData[6];
  void *entries;
  bool FUN_14022a970(void *, unsigned, TESObjectREFR *const &,
                     PowerInputArray *const &, struct IgnoreOldInputs &);
  void FUN_14024a250();
};
struct IgnoreOldInputs {};
struct NetworkInputs {
  void *mapPolicy;
  InputMap inputs;
};
class WireSet;
struct ConnectionState {
  TESObjectREFR *&changedReference;
  const bool &interrupts;
  WireSet &disconnected;
};
struct PowerNode {
  unsigned formID;
};
struct CollectPowerNode {
  ConnectionState &state;
  void *generators;
  void *interrupted;
  NetworkInputs &network;
  unsigned operator()(const PowerNode &arNode) const;
};
extern TESForm *FUN_140152c90(unsigned);
extern ActorValue &FUN_14006b1f0();
extern bool FUN_1401fc360(TESObjectREFR &);
extern bool FUN_140202360(WireSet *, TESObjectREFR *);
extern unsigned FUN_14021ee80(void *, TESObjectREFR *const &);
extern bool FUN_1400674e0(void *, TESObjectREFR *const &,
                          TESObjectREFR *const &);
extern void FUN_140227990(ExtraDataList *, const VisitPowerInputs &);
extern void FUN_141b10830(unsigned &, uint64_t, unsigned);
inline unsigned HashReference(TESObjectREFR *ref) {
  unsigned hash;
  FUN_141b10830(hash, reinterpret_cast<uint64_t>(ref), 0);
  return hash;
}
inline float GeneratedPower(TESObjectREFR &ref) {
  ActorValueInfo *info = FUN_14006b1f0().powerGenerated;
  ActorValueReader &values =
      reinterpret_cast<ActorValueReader &>(static_cast<ActorValueOwner &>(ref));
  return values.GetBaseActorValue(*info);
}
inline float RequiredInputs(TESObjectREFR &ref) {
  ActorValueInfo *info = FUN_14006b1f0().inputCount;
  return ref.GetActorValue(*info);
}

// <lambda_ad2bacf630a3b2a6c2dc56862e4d85e3>::operator()
// src: PC_PDB_2019 0x140202550
unsigned CollectPowerNode::operator()(const PowerNode &arNode) const {
  TESObjectREFR *prefr =
      static_cast<TESObjectREFR *>(FUN_140152c90(arNode.formID));
  TESObjectREFR *found = prefr;
  if (found) {
    if (GeneratedPower(*found) > 0) {
      ConnectionState &changes = state;
      TESObjectREFR *source = prefr;
      bool interrupts =
          changes.changedReference &&
                  changes.changedReference->iFormID == source->iFormID
              ? changes.interrupts
              : FUN_1401fc360(*source);
      if (!interrupts && !FUN_140202360(&changes.disconnected, source))
        FUN_14021ee80(generators, prefr);
      else
        FUN_1400674e0(interrupted, prefr, prefr);
    }
    TESObjectREFR *nodeRef = prefr;
    if (nodeRef && static_cast<int>(RequiredInputs(*nodeRef))) {
      PowerInputArray *pinputsA = new PowerInputArray;
      if (pinputsA) {
        ExtraDataList *extra = prefr->spExtraList.pPtr;
        FUN_140227990(extra, VisitPowerInputs(prefr, pinputsA));
        if (pinputsA->size) {
          InputMap &map = network.inputs;
          unsigned hash = HashReference(prefr);
          IgnoreOldInputs handler;
          while (
              !map.FUN_14022a970(map.entries, hash, prefr, pinputsA, handler))
            map.FUN_14024a250();
        } else
          pinputsA->FUN_14023d530(1);
      }
    }
  }
  return 1;
}
}   // namespace f4m_140202550
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
