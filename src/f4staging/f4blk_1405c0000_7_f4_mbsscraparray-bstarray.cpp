// src/f4staging/f4blk_1405c0000_7_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSExtraData.h"
#include "TESForm.h"
#include <new>

// @f4 0x1405c7a40
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1405c7a40 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESBoundObject;
class TESNPC {
public:
  class InstanceData;
};
struct BlockHeader {
  unsigned length : 24, id : 8;
};
class BSDataBufferHeapAllocator;
template <unsigned N, class Alloc> class BSTDataBuffer {
public:
  char *pBuffer;
  unsigned uiSize;
  template <class T> unsigned Elements(unsigned id, const T *&values) const {
    const BlockHeader *headers =
        pBuffer ? reinterpret_cast<const BlockHeader *>(pBuffer + uiSize) : 0;
    if (headers) {
      unsigned offset = 0;
      for (unsigned i = 0; i < N; ++i, ++headers) {
        if (headers->id == id) {
          values = reinterpret_cast<const T *>(pBuffer + offset);
          return headers->length / sizeof(T);
        }
        if (headers->id == 255)
          break;
        offset += headers->length;
      }
    }
    values = 0;
    return 0;
  }
};

namespace BGSMod {
namespace Property {
struct Mod {
  uint64_t Data;
  unsigned uiTarget : 11, eOp : 2, eType : 3;
  short sStep;
};
} // namespace Property
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
  template <class F> __forceinline int VisitProperties(const F &fn) const {
    const Property::Mod *props;
    unsigned count = Elements(1, props);
    int result = 1;
    for (unsigned i = 0; result == 1 && i < count; ++i)
      result = fn(props[i]);
    return result;
  }
};
namespace Template {
class Item {
public:
  char fullName[16];
  Container properties;
};
} // namespace Template
namespace Attachment {
class Mod : public TESForm {
public:
  bool HasFormFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
  char descriptiveComponents[0x88 - 0x20];
  Container properties;
  char attachmentKeywords[0xc2 - 0x98];
  unsigned char cTargetFormType, cMaxRank, cLvlsPerTierScaledOffset;
  char cPriority;
};
} // namespace Attachment
} // namespace BGSMod

struct ObjectIndexData {
  unsigned objectID;
  unsigned char index, rank, disabled;
};
class PriorityArray : public BSTArray<char, BSScrapArrayAllocator> {
public:
  PriorityArray() {
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), 32,
                   1);
  }
  void Add(char value) {
    unsigned i = AddUninitialized(
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, 1);
    new (static_cast<char *>(data) + i) char(value);
  }
  ~PriorityArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
struct TESNPCModPriorityCollector {
  PriorityArray &priorities;
};
struct PriorityVisit {
  bool &skipFlagged;
  TESNPCModPriorityCollector &collector;
};
extern BGSMod::Attachment::Mod *FUN_14003ca20(unsigned);
class BGSObjectInstanceExtra : public BSExtraData {
public:
  const BSTDataBuffer<1, BSDataBufferHeapAllocator> *pValues;
  unsigned short usItemIndex;
  const BGSMod::Template::Item *GetItem(const TESBoundObject &) const;
  template <class F> __forceinline void VisitModIndices(const F &fn) const {
    if (pValues) {
      const ObjectIndexData *mods;
      unsigned count = pValues->Elements(0, mods);
      for (unsigned i = 0; i < count; ++i) {
        BGSMod::Attachment::Mod *mod = FUN_14003ca20(mods[i].objectID);
        if (mod && !fn(*mod, mods[i]))
          break;
      }
    }
  }
  template <class F> __forceinline void VisitMods(const F &fn) const {
    VisitModIndices(
        [&fn](BGSMod::Attachment::Mod &mod,
              const ObjectIndexData &entry) -> int { return fn(mod, entry); });
  }
  template <class F>
  __forceinline void VisitActiveMods(const F &fn, bool skipFlagged) const {
    VisitMods([&skipFlagged, &fn](BGSMod::Attachment::Mod &mod,
                                  const ObjectIndexData &entry) -> int {
      if (!entry.disabled && !(skipFlagged && mod.HasFormFlag(7)))
        return fn(mod, entry.rank);
      return 1;
    });
  }
  template <class Functor>
  void ForEachObjectModPropertyModAndRank(const Functor &arFunctor,
                                          const TESBoundObject *apObject,
                                          bool abInOpOrder) const;
};
extern void FUN_1405c7950(const BGSObjectInstanceExtra *,
                          PriorityVisit *const &);
extern BGSMod::Template::Item *FUN_140050bd0(const BGSMod::Template::Item *);
struct NPCPropertyHandler {
  void (*apply)(TESNPC::InstanceData &, const BGSMod::Property::Mod &,
                const TESBoundObject *, unsigned char);
  char metadata[40];
};
extern NPCPropertyHandler DAT_143715700[];
struct ApplyNPCProperty {
  TESNPC::InstanceData *const &data;
  const TESBoundObject *const &object;
};
template <class Functor> struct PropertyVisitor {
  unsigned &filter;
  bool &foundAdd, &foundMul;
  const Functor &functor;
  const BGSMod::Attachment::Mod *&currentMod;
  unsigned char &currentRank;
  int operator()(const BGSMod::Property::Mod &prop) const {
    if (filter != 3) {
      if (prop.eOp == 1)
        foundAdd = true;
      else if (prop.eOp == 2)
        foundMul = true;
      if (filter != 3 && prop.eOp != filter)
        return 1;
    }
    unsigned char rank = currentRank;
    if (currentMod && currentMod->cTargetFormType &&
        currentMod->cTargetFormType != 45)
      return 1;
    unsigned target = prop.uiTarget;
    if (target < 6) {
      const NPCPropertyHandler &handler = DAT_143715700[target];
      if (handler.apply)
        handler.apply(*functor.data, prop, functor.object, rank);
    }
    return 1;
  }
};
extern int FUN_1405c7f50(const BGSMod::Container *,
                         const PropertyVisitor<ApplyNPCProperty> &);
// The callable holds references to the instance-data and bound-object pointers.
// src: PC_PDB_2019 0x1405c7a40
template <>
void BGSObjectInstanceExtra::ForEachObjectModPropertyModAndRank<
    ApplyNPCProperty>(const ApplyNPCProperty &arFunctor,
                      const TESBoundObject *apObject, bool abInOpOrder) const {
  if (!pValues && usItemIndex == 0xffff)
    return;
  const BGSMod::Attachment::Mod *pcurrentmod = 0;
  unsigned char ccurrentrank = 1;
  bool bfoundadd = false, bfoundmul = false;
  unsigned efilter = abInOpOrder ? 0 : 3;
  PropertyVisitor<ApplyNPCProperty> propvisitor = {
      efilter, bfoundadd, bfoundmul, arFunctor, pcurrentmod, ccurrentrank};
  PriorityArray priorityA;
  priorityA.Add(0);
  if (abInOpOrder) {
    bool skipFlagged = true;
    TESNPCModPriorityCollector collector = {priorityA};
    PriorityVisit visit = {skipFlagged, collector};
    PriorityVisit *visitor = &visit;
    FUN_1405c7950(this, visitor);
  }
  for (unsigned i = 0; i < priorityA.size;) {
    char cpri = static_cast<const char *>(priorityA.data)[i++];
    efilter = abInOpOrder ? 0 : 3;
    for (unsigned pass = 0; pass < 3;) {
      if (apObject && !cpri) {
        for (const BGSMod::Template::Item *item = GetItem(*apObject); item;
             item = FUN_140050bd0(item)) {
          item->properties.VisitProperties(propvisitor);
        }
      }
      VisitActiveMods(
          [&](BGSMod::Attachment::Mod &attachment,
              unsigned char newRank) -> int {
            if (!abInOpOrder || attachment.cPriority == cpri) {
              pcurrentmod = &attachment;
              ccurrentrank = newRank;
              FUN_1405c7f50(&attachment.properties, propvisitor);
              pcurrentmod = 0;
              ccurrentrank = 1;
            }
            return 1;
          },
          false);
      if (!abInOpOrder)
        break;
      ++pass;
      if (pass == 1 && !bfoundadd)
        ++pass;
      if (pass == 1)
        efilter = 1;
      else if (pass == 2) {
        if (!bfoundmul)
          break;
        efilter = 2;
      }
    }
  }
}
}   // namespace f4m_1405c7a40
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
