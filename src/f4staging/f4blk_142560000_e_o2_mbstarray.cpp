// src/f4staging/f4blk_142560000_e_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include <stdlib.h>
#include <string.h>
#include <vector>

// @f4 0x14256eef0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14256eef0 {
#define BSTARRAY_SPECIAL_MEMBERS

extern const char DAT_142c4bb83[];
class DynamicMemoryManagementPol;
template <class Char, int Max, class Policy> class BSStringT {
public:
  Char *pString;
  unsigned short sLen, sMaxLen;
  int SPrintF(const Char *apFormat, ...);
  bool Set(const Char *apString, size_t auiMaxLen = 0);
  BSStringT(const Char *text) : pString(0), sLen(0), sMaxLen(0) { Set(text); }
  ~BSStringT() {
    if (pString)
      delete[] pString;
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace bnet {
enum Platform : int;
template <int N> class FixedString {
public:
  std::vector<char> m_dynamicBuffer;
  size_t m_length;
  char m_buffer[N];
  const char *c_str() const { return m_dynamicBuffer.capacity() ? m_dynamicBuffer.data() : m_buffer; }
};

template <class T, int N> class FixedVector {
public:
  std::vector<T> m_dynamicBuffer;
  size_t m_length;
  T m_buffer[N];
  const T *cbegin() const { return m_dynamicBuffer.empty() ? m_buffer : m_dynamicBuffer.data(); }
};

class MediaImageFile {
public:
  FixedString<300> m_url;
  int m_format;
  uint64_t m_fileSize;
  int m_size;
  size_t m_width, m_height;
};
class MediaImage {
public:
  FixedString<70> m_name;
  FixedVector<MediaImageFile, 3> m_files;
};
namespace VCCS {
class Price {
public:
  unsigned m_id;
  uint64_t m_amount, m_originalAmount;
  bool m_isOnSale;
};
} // namespace VCCS
class UgcContent {
public:
  FixedString<10> m_contentId;
  FixedString<128> m_name;
  FixedString<512> m_description;
  FixedString<128> m_product;
  FixedString<33> m_published, m_updated;
  FixedVector<FixedString<64>, 40> m_categories;
  FixedVector<FixedString<10>, 16> m_requiredMods;
  FixedVector<FixedString<128>, 16> m_requiredDlc;
  FixedString<50> m_language;
  FixedVector<Platform, 10> m_platforms;
  int m_entitlementId;
  FixedString<40> m_authorId;
  FixedString<64> m_username;
  int m_projectId, m_branchId, m_version;
  uint64_t m_fileSize;
  FixedString<256> m_urlPreview;
  uint64_t m_previewSize;
  int m_viewCount, m_followerCount, m_likeCount;
  float m_rating;
  int m_ratingCount;
  bool m_isPublished, m_isSubscribed, m_isPublic, m_canBeMarkedPublic;
  FixedString<33> m_canBeMarkedPublicDate;
  bool m_isWip;
  int m_downloadCount, m_weekDownloadCount;
  bool m_isBrief;
  FixedVector<MediaImage, 10> m_mediaImages;
  char linksNotesPlatforms[34608 - 21760];
  bool m_cc_isCreationClubContent;
  unsigned m_cc_catalogItemId;
  struct {
    void *data, *local;
    size_t capacity, length;
    char prices[14464];
  } m_priceList;
  bool m_isBundle;
  const VCCS::Price *GetPrice(const char *externalCurrencyId) const;
};
} // namespace bnet
// The shared end routine here receives the image vector. The loop advances by one image per step.
extern const bnet::MediaImage *FUN_142571cc0(const bnet::FixedVector<bnet::MediaImage, 10> *);
// The category loop advances by one fixed string per step.
extern const bnet::FixedString<64> *FUN_142571c60(const bnet::FixedVector<bnet::FixedString<64>, 40> *);
// The call passes an image and two selectors and reads the URL and file size from its result.
extern const bnet::MediaImageFile *FUN_14259bbf0(const bnet::MediaImage *, int, int);

template <class T> static inline void Reserve(BSTArray<T, BSTArrayHeapAllocator> &array, unsigned count) {
  array.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array), array.capacity, count,
                     sizeof(T));
}

// The category array precedes the string argument.
extern unsigned FUN_14256f840(BSTArray<BSString, BSTArrayHeapAllocator> *, const char *);
extern const char *FUN_14259f550();
namespace BSPlatform {
enum BNetPlatform : int;
BNetPlatform GetBNetPlatform(bnet::Platform aPlatform);

class BNetImage {
public:
  BSString sImageURL;
  uint64_t uiImageSize;
  BNetImage(const char *url, uint64_t size) : sImageURL(url), uiImageSize(size) {}
};
// The array precedes the temporary image passed for insertion.
extern unsigned FUN_142570520(BSTArray<BNetImage, BSTArrayHeapAllocator> *self, BNetImage &&amValue);
class BSCreation {
public:
  bool bIsBrief, bIsOwned, bIsBundle;
  BSString sTitle, sDescription, sAuthorName, sAuthorEmail;
  BNetImage PreviewImage;
  BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
  BNetPlatform Platform;
  BSTArray<BSString, BSTArrayHeapAllocator> Categories;
  BSString sContentId;
  int iContentId, iEntitlementId;
  BSString sCatalogItemId;
  bool bIsPublished, bIsPublic;
  BSString sLastUpdated;
  int iProjectId, iBranchId, iVersion;
  uint64_t uiFileSize;
  bool bOnSale;
  unsigned uiPriceId;
  uint64_t uiOriginalPrice, uiCurrentPrice;
  void Clear();
  void SetCreation(const bnet::UgcContent &arContent);
};
// src: PC_PDB_2019 0x14256eef0
void BSCreation::SetCreation(const bnet::UgcContent &arContent) {
  Clear();
  if (!arContent.m_cc_isCreationClubContent)
    return;
  bIsBrief = arContent.m_isBrief;
  bIsOwned = arContent.m_isSubscribed;
  bIsBundle = arContent.m_isBundle;
  sTitle.Set(arContent.m_name.c_str());
  sDescription.Set(arContent.m_description.c_str());
  sAuthorName.Set(arContent.m_username.c_str());
  sAuthorEmail.Set(DAT_142c4bb83);
  if (arContent.m_urlPreview.m_length) {
    PreviewImage.sImageURL.Set(arContent.m_urlPreview.c_str());
    PreviewImage.uiImageSize = arContent.m_previewSize;
  }
  if (arContent.m_platforms.m_length > 0)
    Platform = GetBNetPlatform(arContent.m_platforms.cbegin()[0]);
  for (auto it = arContent.m_categories.cbegin(); it != FUN_142571c60(&arContent.m_categories); ++it)
    FUN_14256f840(&Categories, it->c_str());
  const auto &catalogItemId = arContent.m_cc_catalogItemId;
  const auto &entitlementId = arContent.m_entitlementId;
  const char *id = arContent.m_contentId.c_str();
  if (id && *id) {
    sContentId.Set(id);
    iContentId = int(_strtoi64(id, 0, 10));
  } else {
    sContentId.Set(DAT_142c4bb83);
    iContentId = 0;
  }
  iEntitlementId = entitlementId;
  sCatalogItemId.SPrintF("%d", static_cast<int>(catalogItemId));
  bIsPublished = arContent.m_isPublished;
  bIsPublic = arContent.m_isPublic;
  sLastUpdated.Set(arContent.m_updated.c_str());
  iProjectId = arContent.m_projectId;
  iBranchId = arContent.m_branchId;
  iVersion = arContent.m_version;
  uiFileSize = arContent.m_fileSize;
  if (arContent.m_priceList.length > 0) {
    const bnet::VCCS::Price *price = arContent.GetPrice(FUN_14259f550());
    if (price) {
      bOnSale = price->m_isOnSale;
      uiPriceId = price->m_id;
      uiOriginalPrice = price->m_originalAmount;
      uiCurrentPrice = price->m_amount;
    }
  }
  if (!arContent.m_isBrief) {
    const auto &images = arContent.m_mediaImages;
    Reserve(DetailedImages, unsigned(images.m_length));
    for (auto it = images.cbegin(); it != FUN_142571cc0(&images); ++it) {
      if (strcmp(it->m_name.c_str(), "preview") == 0)
        continue;
      const bnet::MediaImageFile *file = FUN_14259bbf0(it, 0, 1);
      if (file) {
        const uint64_t size = file->m_fileSize;
        FUN_142570520(&DetailedImages, BNetImage(file->m_url.c_str(), size));
      }
    }
  }
}
} // namespace BSPlatform
}   // namespace f4m_14256eef0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
