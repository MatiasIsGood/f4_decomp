// src/f4staging/f4blk_140b70000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140b750f0
namespace f4m_140b750f0 {
class DynamicMemoryManagementPol;
template <class Char, int Max, class Policy> class BSStringT {
public:
  Char *pString;
  unsigned short sLen, sMaxLen;
  bool Set(const Char *, size_t);
  BSStringT(const BSStringT &s) : pString(0), sLen(0), sMaxLen(0) {
    Set(s.pString ? s.pString : "", 0);
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
  template <class P>
  void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);

public:
  BSTArray(const BSTArray &);
};
namespace BSPlatform {
class BNetImage {
public:
  BSString sImageURL;
  unsigned __int64 uiImageSize;
};
enum BNetPlatform : int;
class BSUserContent {
public:
  enum DLC : int;
  class ReleaseNote;
  bool bIsBrief;
  BSString sTitle;
  BSString sDescription;
  BSString sAuthorName;
  BSString sAuthorId;
  BSString sContentId;
  int iContentId;
  int iEntitlementId;
  bool bIsPublished;
  bool bIsPublic;
  bool bIsWIP;
  BSString sLastUpdated;
  int iProjectId;
  int iBranchId;
  int iVersion;
  unsigned __int64 uiFileSize;
  float fRating;
  int iRatingCount;
  int iViewCount;
  int iLikeCount;
  int iFollowerCount;
  int iTotalDownloadCount;
  int iWeekDownloadCount;
  BNetImage PreviewImage;
  BSTArray<BNetImage> DetailedImages;
  BSTArray<BNetPlatform> Platforms;
  BSTArray<BSString> Categories;
  BSTArray<BSString> RequiredMods;
  BSTArray<DLC> RequiredDLC;
  BSTArray<ReleaseNote> ReleaseNotes;
};
} // namespace BSPlatform
extern void FUN_140b76910(void *, const void *);
extern void FUN_140b76a00(void *, const void *);
template <>
inline BSTArray<BSPlatform::BNetPlatform>::BSTArray(const BSTArray &other) {
  FUN_140b76910(this, &other);
}
template <>
inline BSTArray<BSPlatform::BSUserContent::DLC>::BSTArray(
    const BSTArray &other) {
  FUN_140b76a00(this, &other);
}

template <class T, class Allocator>
template <class P>
// src: PC_PDB_2019 0x140b750f0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex,
                                            unsigned aiCount, P aP0) {
  T *next = static_cast<T *>(this->data) + aiStartIndex;
  for (unsigned i = 0; i < aiCount; ++i, ++next)
    new (next) T(aP0);
}
template void BSTArray<BSPlatform::BSUserContent>::ConstructItems<
    const BSPlatform::BSUserContent &>(unsigned, unsigned,
                                       const BSPlatform::BSUserContent &);
}   // namespace f4m_140b750f0

// @f4 0x140b753a0
namespace f4m_140b753a0 {
extern bool FUN_140044040(void *self, char const *apString, unsigned __int64 auiMaxLen);
class DynamicMemoryManagementPol;
template <class Char, int Max, class Policy> class BSStringT {
public:
  Char *pString;
  unsigned short sLen, sMaxLen;
  BSStringT(const BSStringT &s) : pString(0), sLen(0), sMaxLen(0) {
    FUN_140044040(this, s.pString ? s.pString : "", 0);
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
  template <class P>
  void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);

};
namespace BSPlatform {
class BSUserContent {
public:
    class ReleaseNote {
        BSString first, second, third, fourth, fifth;
        unsigned version;
    };
};
}
typedef BSPlatform::BSUserContent::ReleaseNote Note;
template<> template<>
// src: PC_PDB_2019 0x140b753a0
void BSTArray<Note>::ConstructItems<const Note&>(unsigned aiStartIndex, unsigned aiCount, const Note& aP0) {
    Note* next = static_cast<Note*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Note(aP0);
}
}   // namespace f4m_140b753a0
