// src/f4staging/f4blk_1404a0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSimpleList.h"

// @f4 0x1404a0420
namespace f4m_1404a0420 {
class BSScrapArrayAllocator {
public:
  void *scrapHeap;
  void *data;
  unsigned capacity;
};
extern const void *DAT_142c49db8[], *DAT_142c496c8[];
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b114b0(BSScrapArrayAllocator *);
extern bool FUN_141b10f40(BSTArrayBase*, void*, unsigned, unsigned, unsigned);
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
  BSTArrayBase elements;
  struct Functor {
    const void **vtable;
    BSScrapArrayAllocator *allocator;
  };

public:
  BSScrapArray() {
    scrapHeap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(&elements);
  }
  ~BSScrapArray() {
    if (data) {
      FUN_141b114b0(this);
      elements.size = 0;
    }
    FUN_141b10fc0(&elements);
  }
  unsigned size() const { return elements.size; }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  void reserve(unsigned count) {
    Functor f = {DAT_142c49db8, this};
    FUN_141b10f40(&elements, &f, capacity, count, sizeof(T));
  }
  void append(const T &value) {
    Functor f = {DAT_142c49db8, this};
    unsigned index = elements.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
        sizeof(T));
    f.vtable = DAT_142c496c8;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};

class TESObjectREFR;
class TESCondition { void* head; };
extern bool FUN_14072af80(TESCondition const*, TESObjectREFR*, TESObjectREFR*);
extern unsigned FUN_141b12c80(unsigned);
class TESForm {
public:
    virtual ~TESForm();
    char header[8];
    unsigned formFlags;
    char rest[12];
    bool IsDeleted() const { return static_cast<unsigned char>(formFlags >> 5) & 1; }
};
class NiFormArray {
public:
    char header[0x14];
    unsigned count;
};
extern TESForm* FUN_1401e21e0(NiFormArray const*, unsigned);
class BGSCameraShot {
public:
    char form[0xa0];
    TESCondition Conditions;
};
typedef BSSimpleList<BGSCameraShot*> ShotNode;
inline bool IsEmpty(const ShotNode& node) { return !node.m_pkNext && !node.m_item; }
class BGSCameraPath : public TESForm {
public:
    TESCondition Conditions;
    ShotNode ShotList;
    unsigned char data;
    NiFormArray* pChildPaths;
    BGSCameraPath *pParentPath, *pPrevPath;
    BGSCameraPath* GetCameraPathToPlay(TESObjectREFR*, TESObjectREFR*);
};
// src: PC_PDB_2019 0x1404a0420
BGSCameraPath* BGSCameraPath::GetCameraPathToPlay(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef) {
    BGSCameraPath* result = 0;
    if (!IsDeleted() && FUN_14072af80(&Conditions, apActionRef, apTargetRef)) {
        if ((data & 0x80) || !IsEmpty(ShotList))
            result = this;
        unsigned count = pChildPaths ? pChildPaths->count : 0;
        if (count) {
            BGSCameraPath* descendant = 0;
            BSScrapArray<unsigned> CameraPathsA;
            CameraPathsA.reserve(count);
            for (unsigned i = 0; i < count; ++i)
                CameraPathsA.append(i);
            if ((data & 0x40) && CameraPathsA.size() > 1) {
                for (unsigned i = CameraPathsA.size() - 1; i > 0; --i) {
                    unsigned j = FUN_141b12c80(i + 1);
                    unsigned& a = CameraPathsA[i];
                    unsigned& b = CameraPathsA[j];
                    unsigned tmp = a;
                    a = b;
                    b = tmp;
                }
            }
            for (unsigned i = 0; i < CameraPathsA.size(); ++i) {
                unsigned index = CameraPathsA[i];
                BGSCameraPath* child = pChildPaths ? dynamic_cast<BGSCameraPath*>(FUN_1401e21e0(pChildPaths, index)) : 0;
                if (child)
                    descendant = child->GetCameraPathToPlay(apActionRef, apTargetRef);
                if (descendant) {
                    ShotNode* node = &descendant->ShotList;
                    while (node && !IsEmpty(*node)) {
                        BGSCameraShot* shot = node->m_item;
                        if (shot && FUN_14072af80(&shot->Conditions, apActionRef, apTargetRef))
                            break;
                        node = node->m_pkNext;
                    }
                    if (node && !IsEmpty(*node))
                        break;
                    descendant = 0;
                }
            }
            if (descendant)
                result = descendant;
        }
    }
    return result;
}
}   // namespace f4m_1404a0420
