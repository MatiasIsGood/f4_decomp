// src/f4staging/f4blk_140310000_7_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSExtraData.h"
#include "TESForm.h"
#include <new>

// @f4 0x140317d50
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140317d50 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSDataBufferHeapAllocator;
template <int N, class Allocator> class BSTDataBuffer {
  struct Header {
    unsigned bytes : 24;
    unsigned kind : 8;
  };

public:
  char *pBuffer;
  unsigned uiSize;
  template <class T> __forceinline void find(unsigned kind, const T *&data, unsigned &count) const {
    if (pBuffer) {
      const Header *entry = reinterpret_cast<const Header *>(pBuffer + uiSize);
      if (entry) {
        unsigned offset = 0;
        for (unsigned i = 0; i < N; ++i, ++entry) {
          if (entry->kind == kind) {
            data = reinterpret_cast<const T *>(pBuffer + offset);
            count = entry->bytes / sizeof(T);
            return;
          }
          if (entry->kind == 255)
            break;
          offset += entry->bytes;
        }
      }
    }
    data = 0;
    count = 0;
  }
};

namespace BGSMod {
namespace Property {
enum Operation { Set, Multiply, Add, All };
struct Mod {
  unsigned __int64 Data;
  unsigned uiTarget : 11;
  unsigned eOp : 2;
  unsigned eType : 3;
  short sStep;
};
} // namespace Property
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
  __forceinline const Property::Mod *PropertyMods(unsigned &arCount) const {
    const Property::Mod *data;
    find(1, data, arCount);
    return data;
  }
  template <class Visitor> __forceinline int ForEachPropertyMod(const Visitor &visitor) const {
    unsigned count;
    const Property::Mod *mods = PropertyMods(count);
    int result = 1;
    for (unsigned j = 0; result == 1 && j < count; ++j)
      result = visitor(mods[j]);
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
  char nameDescriptionAndModel[104];
  Container properties;
  char attachmentsAndKeywords[42];
  unsigned char cTargetFormType, cMaxRank, cLvlsPerTierScaledOffset;
  char cPriority;
  __forceinline bool isCollection() const { return ((iFormFlags >> 7) & 1) != 0; }
};
} // namespace Attachment
} // namespace BGSMod

class BGSObjectInstanceExtra : public BSExtraData {
public:
  const BSTDataBuffer<1, BSDataBufferHeapAllocator> *pValues;
  unsigned short usItemIndex;
  template <class Callback> void ForEachModIndexData(const Callback &callback) const;
  template <class Visitor> void ForEachMod(const Visitor &visitor) const;
  template <class Visitor>
  void ForEachAttachmentIndexAndRank(const Visitor &visitor, bool abIgnoreCollections) const;
  template <class Visitor>
  void ForEachObjectModPropertyModAndRank(const Visitor &arFunctor, const TESBoundObject *apObject,
                                          bool abInOpOrder) const;
};

namespace BGSMod {
struct ObjectIndexData {
  unsigned uiObjectID;
  unsigned char ucIndex, ucRank, bDisabled;
};
} // namespace BGSMod
class PriorityArray : public BSTArray<char, BSScrapArrayAllocator> {
public:
  void reserve(unsigned count) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    InitialReserve(functor, count, sizeof(char));
  }
  void addZero() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned i = AddUninitialized(functor, capacity, sizeof(char));
    new (static_cast<char *>(data) + i) char();
  }
  PriorityArray() {
    reserve(32);
    addZero();
  }
  __forceinline ~PriorityArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
struct ModPriorityCollector {
  PriorityArray &priorities;
};
struct PriorityVisit {
  const bool &ignoreCollections;
  const ModPriorityCollector &collector;
};
struct IndexVisit {
  const PriorityVisit &visit;
};

// These calls pass the instance or item as the first argument and return an item pointer.
extern const BGSMod::Template::Item *FUN_14003b950(const BGSObjectInstanceExtra *, const TESBoundObject &);
extern const BGSMod::Template::Item *FUN_140050bd0(const BGSMod::Template::Item *);
extern BGSMod::Attachment::Mod *FUN_14003ca20(unsigned);
// The callback argument points to a capture that refers to the priority visitor.
extern void FUN_140317b90(const BGSObjectInstanceExtra *, const IndexVisit &);
struct PropertyVisitor;
// The property callback receives the captured filter, operation flags, object, mod and rank by reference.
extern int FUN_140318200(const BGSMod::Container *, const PropertyVisitor &);

class TESFurniture {
public:
  struct InstanceData;
};
struct FurniturePropertyVisitor {
  TESFurniture::InstanceData *&instance;
  const TESBoundObject *&object;
  typedef void (*Apply)(TESFurniture::InstanceData &, const BGSMod::Property::Mod &, const TESBoundObject *,
                        unsigned char);
  struct Definition {
    Apply pSetFunc;
    const void *pGetFunc;
    const char *pName;
    const void *pDisplayName;
    const void *pDisplayScale;
    bool bHigherIsBad;
  };
  void operator()(const BGSMod::Property::Mod &property, const BGSMod::Attachment::Mod *mod,
                  unsigned char rank) const;
};
extern const FurniturePropertyVisitor::Definition DAT_1436e33e8[];
__forceinline void FurniturePropertyVisitor::operator()(const BGSMod::Property::Mod &property,
                                                        const BGSMod::Attachment::Mod *mod,
                                                        unsigned char rank) const {
  if (mod && mod->cTargetFormType && mod->cTargetFormType != 42)
    return;
  unsigned target = property.uiTarget;
  if (target < 1) {
    Apply apply = DAT_1436e33e8[target].pSetFunc;
    if (apply)
      apply(*instance, property, object, rank);
  }
}

using namespace BGSMod;
struct PropertyVisitor {
  Property::Operation &efilter;
  bool &bfoundmul;
  bool &bfoundadd;
  const FurniturePropertyVisitor &arFunctor;
  Attachment::Mod *&pcurrentmod;
  unsigned char &ccurrentrank;
  PropertyVisitor(Property::Operation &filter, bool &add, bool &mul, const FurniturePropertyVisitor &apply,
                  Attachment::Mod *&mod, unsigned char &rank)
      : efilter(filter), bfoundmul(mul), bfoundadd(add), arFunctor(apply), pcurrentmod(mod),
        ccurrentrank(rank) {}
  __forceinline int operator()(const Property::Mod &prop) const {
    if (efilter != Property::All) {
      if (prop.eOp == Property::Multiply)
        bfoundmul = true;
      else if (prop.eOp == Property::Add)
        bfoundadd = true;
    }
    if (efilter == Property::All || prop.eOp == efilter)
      arFunctor(prop, pcurrentmod, ccurrentrank);
    return 1;
  }
};
struct RankedModVisitor {
  const bool &abInOpOrder;
  const char &cpri;
  Attachment::Mod *&pcurrentmod;
  unsigned char &ccurrentrank;
  const PropertyVisitor &propvisitor;
  RankedModVisitor(const bool &ordered, const char &priority, Attachment::Mod *&mod, unsigned char &rank,
                   PropertyVisitor &properties)
      : abInOpOrder(ordered), cpri(priority), pcurrentmod(mod), ccurrentrank(rank), propvisitor(properties) {}
  __forceinline int operator()(Attachment::Mod &mod, unsigned char rank) const {
    if (!abInOpOrder || mod.cPriority == cpri) {
      pcurrentmod = &mod;
      ccurrentrank = rank;
      FUN_140318200(&mod.properties, propvisitor);
      pcurrentmod = 0;
      ccurrentrank = 1;
    }
    return 1;
  }
};

struct ModIndexVisitor {
  const bool &ignoreCollections;
  const RankedModVisitor &visitor;
  __forceinline int operator()(Attachment::Mod &mod, const ObjectIndexData &entry) const {
    if (!entry.bDisabled && (!ignoreCollections || !mod.isCollection()))
      return visitor(mod, entry.ucRank);
    return 1;
  }
};
template <class Callback>
__forceinline void BGSObjectInstanceExtra::ForEachModIndexData(const Callback &callback) const {
  if (pValues) {
    unsigned count;
    const ObjectIndexData *entries;
    pValues->find(0, entries, count);
    for (unsigned j = 0; j < count; ++j) {
      const ObjectIndexData &entry = entries[j];
      if (!callback(entry))
        break;
    }
  }
}
template <class Visitor> struct ModLookupVisitor {
  const Visitor &visitor;
  __forceinline int operator()(const ObjectIndexData &entry) const {
    Attachment::Mod *mod = FUN_14003ca20(entry.uiObjectID);
    if (mod)
      return visitor(*mod, entry);
    return 1;
  }
};
template <class Visitor> __forceinline void BGSObjectInstanceExtra::ForEachMod(const Visitor &visitor) const {
  ModLookupVisitor<Visitor> findMod = {visitor};
  ForEachModIndexData(findMod);
}
template <class Visitor>
__forceinline void BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank(const Visitor &visitor,
                                                                         bool abIgnoreCollections) const {
  ModIndexVisitor callback = {abIgnoreCollections, visitor};
  ForEachMod(callback);
}

// The named visitor represents the caller's anonymous type. Its two captures supply the instance and base
// object. src: PC_PDB_2019 0x140317d50
template <>
void BGSObjectInstanceExtra::ForEachObjectModPropertyModAndRank<FurniturePropertyVisitor>(
    const FurniturePropertyVisitor &arFunctor, const TESBoundObject *apObject, bool abInOpOrder) const {
  if (!pValues && usItemIndex == 0xffff)
    return;
  Attachment::Mod *pcurrentmod = 0;
  unsigned char ccurrentrank = 1;
  Property::Operation efilter = abInOpOrder ? Property::Set : Property::All;
  bool bfoundmul = false, bfoundadd = false;
  PropertyVisitor propvisitor(efilter, bfoundadd, bfoundmul, arFunctor, pcurrentmod, ccurrentrank);
  PriorityArray priorityA;
  if (abInOpOrder) {
    const bool ignoreCollections = true;
    ModPriorityCollector collector = {priorityA};
    PriorityVisit visit = {ignoreCollections, collector};
    IndexVisit indexVisit = {visit};
    FUN_140317b90(this, indexVisit);
  }
  for (unsigned i = 0; i < priorityA.size;) {
    char cpri = static_cast<const char *>(priorityA.data)[i++];
    efilter = abInOpOrder ? Property::Set : Property::All;
    for (unsigned pass = 0; pass < 3;) {
      if (apObject && cpri == 0) {
        for (const Template::Item *item = FUN_14003b950(this, *apObject); item; item = FUN_140050bd0(item)) {
          item->properties.ForEachPropertyMod(propvisitor);
        }
      }
      RankedModVisitor visit(abInOpOrder, cpri, pcurrentmod, ccurrentrank, propvisitor);
      ForEachAttachmentIndexAndRank(visit, false);
      if (!abInOpOrder)
        break;
      ++pass;
      if (pass == 1 && !bfoundmul)
        ++pass;
      if (pass == 1)
        efilter = Property::Multiply;
      else if (pass == 2) {
        if (!bfoundadd)
          break;
        efilter = Property::Add;
      }
    }
  }
}
}   // namespace f4m_140317d50
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
