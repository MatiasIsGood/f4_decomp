// src/f4staging/f4blk_142560000_d_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include <vector>

// @f4 0x14256d800
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14256d800 {
// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope_14256d800
{
	FunctorScope_14256d800(A* apAllocator) : functor(apAllocator) {}
	~FunctorScope_14256d800() { functor.allocator = 0; }
	BSTArrayAllocatorFunctor<A> functor;
};

#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform
{
	class BSUserContent
	{
	public:
		enum DLC																// src: PDB 1.10.155
		{
			UGC_DLC_NONE = 0,
			UGC_AUTOMATRON = 1,
			UGC_WASTELAND_WORKSHOP = 2,
			UGC_FAR_HARBOR = 3,
			UGC_CONTRAPTIONS = 4,
			UGC_VAULT_TEC = 5,
			UGC_NUKA_WORLD = 6
		};

		void AddRequiredDLC(DLC aRequiredDLC);

		unsigned char m_unknown[0x128];											// 0x000: title, description, author and image data
		BSTArray<DLC, BSTArrayHeapAllocator> RequiredDLC;						// 0x128
	};
}

// src: PDB 1.10.155 (BSTArrayIterator<DLC>): a cursor over the array's block
template <class T>
class BSTArrayIterator
{
public:
	bool operator!=(const BSTArrayIterator<T>& aRhs) const { return pCurrent != aRhs.pCurrent; }
	BSTArrayIterator<T>& operator++() { ++pCurrent; return *this; }
	T& operator*() const { return *pCurrent; }

	T* pCurrent;
};

typedef BSPlatform::BSUserContent::DLC DLC;
typedef BSTArray<DLC, BSTArrayHeapAllocator> DLCArray;
typedef BSTArrayIterator<DLC> DLCIterator;

// src: PDB 1.10.155: BSTArray<DLC, BSTArrayHeapAllocator>::begin and ::end, out of line in the game
DLCIterator* FUN_140b7a540(DLCArray& aArray, DLCIterator& aResult);
DLCIterator* FUN_140b7a730(DLCArray& aArray, DLCIterator& aResult);

// src: PC_PDB_2019 0x14256d800
void BSPlatform::BSUserContent::AddRequiredDLC(DLC aRequiredDLC)
{
	if (aRequiredDLC == UGC_DLC_NONE)
		return;

	DLCArray& dlcs = RequiredDLC;

	DLCIterator it;
	DLCIterator last;
	FUN_140b7a540(dlcs, it);

	bool more = it.pCurrent != FUN_140b7a730(dlcs, last)->pCurrent;
	DLC* pCurrent = it.pCurrent;
	while (more)
	{
		if (*pCurrent == aRequiredDLC)
			return;

		++pCurrent;
		more = pCurrent != FUN_140b7a730(dlcs, last)->pCurrent;
	}

	// the allocator callback the array's growth path hands to AddUninitialized
	uint32_t index;
	{
		FunctorScope_14256d800<BSTArrayHeapAllocator> scope(&dlcs);
		index = dlcs.AddUninitialized(scope.functor, dlcs.capacity, sizeof(DLC));
	}
	if (index != (uint32_t)-1)
	{
		DLC* pItem = static_cast<DLC*>(dlcs.data) + index;
		if (pItem)
			*pItem = aRequiredDLC;
	}
}
}   // namespace f4m_14256d800
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256daf0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14256daf0 {
#define BSTARRAY_SPECIAL_MEMBERS

extern const char DAT_142c4bb83[];
class DynamicMemoryManagementPol;
template<class Char, int Max, class Policy> class BSStringT {
public:
    Char* pString;
    unsigned short sLen, sMaxLen;
    bool Set(const Char* apString, size_t auiMaxLen = 0);
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT(const Char* text) : pString(0), sLen(0), sMaxLen(0) { Set(text); }
    ~BSStringT() { if (pString) delete[] pString; }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace bnet {
enum Platform : int;
template<int N> class FixedString {
public:
    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
    const char* c_str() const {
        return m_dynamicBuffer.capacity() ? m_dynamicBuffer.data() : m_buffer;
    }
};

template<class T, int N> class FixedVector {
public:
    std::vector<T> m_dynamicBuffer;
    size_t m_length;
    T m_buffer[N];
    const T* cbegin() const {
        return m_dynamicBuffer.empty() ? m_buffer : m_dynamicBuffer.data();
    }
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
class MediaLink {
public:
    FixedString<70> m_name;
    int m_linkType;
    FixedString<300> m_url;
};
class UgcReleaseNote {
public:
    FixedString<10> m_id;
    int m_version;
    FixedString<32> m_versionName;
    FixedString<512> m_description;
    Platform m_platform;
    FixedString<33> m_published, m_updated;
};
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
    FixedVector<MediaLink, 10> m_mediaLinks;
    FixedVector<UgcReleaseNote, 10> m_releaseNotes;
};
}

// These end calls take distinct vectors. The image and mod loops advance by their own element sizes.
extern const bnet::MediaImage* FUN_142571cc0(const bnet::FixedVector<bnet::MediaImage, 10>*);
extern const bnet::FixedString<64>* FUN_142571c60(const bnet::FixedVector<bnet::FixedString<64>, 40>*);
extern const bnet::FixedString<10>* FUN_142571c30(const bnet::FixedVector<bnet::FixedString<10>, 16>*);
extern const bnet::FixedString<128>* FUN_142571c90(const bnet::FixedVector<bnet::FixedString<128>, 16>*);
extern const bnet::Platform* FUN_142571d00(const bnet::FixedVector<bnet::Platform, 10>*);
extern const bnet::UgcReleaseNote* FUN_142571ce0(const bnet::FixedVector<bnet::UgcReleaseNote, 10>*);
// The call passes an image and two selectors and reads the URL and file size from its result.
extern const bnet::MediaImageFile* FUN_14259bbf0(const bnet::MediaImage*, int, int);

template<class T> static inline void Reserve(BSTArray<T, BSTArrayHeapAllocator>& array, unsigned count) {
    array.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array), array.capacity, count, sizeof(T));
}

template<class T> static inline unsigned AppendSlot(BSTArray<T, BSTArrayHeapAllocator>& array) {
    return array.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array), array.capacity, sizeof(T));
}

static inline void AppendString(BSTArray<BSString, BSTArrayHeapAllocator>& array, const char* text) {
    unsigned index = AppendSlot(array);
    if (index != UINT32_MAX) {
        BSString* item = static_cast<BSString*>(array.data) + index;
        new (item) BSString(text);
    }
}

template<class T> static inline unsigned AppendValue(BSTArray<T, BSTArrayHeapAllocator>& array, T value) {
    unsigned index = AppendSlot(array);
    if (index != UINT32_MAX) {
        T* items = static_cast<T*>(array.data);
        new (items + index) T(value);
    }
    return index;
}

namespace BSPlatform {
enum BNetPlatform : int;
BNetPlatform GetBNetPlatform(bnet::Platform aPlatform);

class BNetImage {
public:
    BSString sImageURL;
    uint64_t uiImageSize;
    BNetImage(const char* url, uint64_t size) : sImageURL(url), uiImageSize(size) {}
};
class BSUserContent {
public:
    enum DLC : int;
    class ReleaseNote {
    public:
        BSString sDescription, sVersionName, sPublished, sUpdated, sId;
        int iVersion;
        ReleaseNote() {
            sDescription.Set(DAT_142c4bb83);
            sVersionName.Set(DAT_142c4bb83);
            sPublished.Set(DAT_142c4bb83);
            sUpdated.Set(DAT_142c4bb83);
            sId.Set(DAT_142c4bb83);
            iVersion = 0;
        }
    };
    bool bIsBrief;
    BSString sTitle, sDescription, sAuthorName, sAuthorId, sContentId;
    int iContentId, iEntitlementId;
    bool bIsPublished, bIsPublic, bIsWIP;
    BSString sLastUpdated;
    int iProjectId, iBranchId, iVersion;
    uint64_t uiFileSize;
    float fRating;
    int iRatingCount, iViewCount, iLikeCount, iFollowerCount, iTotalDownloadCount, iWeekDownloadCount;
    BNetImage PreviewImage;
    BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
    BSTArray<BNetPlatform, BSTArrayHeapAllocator> Platforms;
    BSTArray<BSString, BSTArrayHeapAllocator> Categories, RequiredMods;
    BSTArray<DLC, BSTArrayHeapAllocator> RequiredDLC;
    BSTArray<ReleaseNote, BSTArrayHeapAllocator> ReleaseNotes;

    void Clear();
    void SetContent(const bnet::UgcContent& arContent);
private:
    DLC ConvertDLC(const char* apDLC) const;
};

extern unsigned FUN_142570520(BSTArray<BNetImage, BSTArrayHeapAllocator>* self, BNetImage&& amValue);
extern void FUN_140b753a0(BSTArray<BSUserContent::ReleaseNote, BSTArrayHeapAllocator>* self,
                          unsigned aiStartIndex, unsigned aiCount, const BSUserContent::ReleaseNote& aP0);

// src: PC_PDB_2019 0x14256daf0
void BSUserContent::SetContent(const bnet::UgcContent& arContent) {
    Clear();
    bIsBrief = arContent.m_isBrief;
    sTitle.Set(arContent.m_name.c_str());
    sDescription.Set(arContent.m_description.c_str());
    sAuthorName.Set(arContent.m_username.c_str());
    sAuthorId.Set(arContent.m_authorId.c_str());
    sContentId.Set(arContent.m_contentId.c_str());
    iContentId = int(_strtoi64(sContentId.pString ? sContentId.pString : DAT_142c4bb83, 0, 10));
    iEntitlementId = arContent.m_entitlementId;
    bIsPublished = arContent.m_isPublished;
    bIsPublic = arContent.m_isPublic;
    bIsWIP = arContent.m_isWip;
    sLastUpdated.Set(arContent.m_updated.c_str());
    iProjectId = arContent.m_projectId;
    iBranchId = arContent.m_branchId;
    iVersion = arContent.m_version;
    uiFileSize = arContent.m_fileSize;
    const float rating = arContent.m_rating;
    fRating = rating;
    iRatingCount = arContent.m_ratingCount;
    iViewCount = arContent.m_viewCount;
    iLikeCount = arContent.m_likeCount;
    iFollowerCount = arContent.m_followerCount;
    iTotalDownloadCount = arContent.m_downloadCount;
    iWeekDownloadCount = arContent.m_weekDownloadCount;
    if (arContent.m_urlPreview.m_length) {
        PreviewImage.sImageURL.Set(arContent.m_urlPreview.c_str());
        PreviewImage.uiImageSize = arContent.m_previewSize;
    }
    if (!arContent.m_isBrief) {
        const auto& images = arContent.m_mediaImages;
        Reserve(DetailedImages, unsigned(images.m_length));
        for (auto image = images.cbegin(); image != FUN_142571cc0(&images); ++image) {
            if (strcmp(image->m_name.c_str(), "preview") == 0)
                continue;
            const auto* file = FUN_14259bbf0(image, 0, 1);
            if (file) {
                const uint64_t size = file->m_fileSize;
                FUN_142570520(&DetailedImages, BNetImage(file->m_url.c_str(), size));
            }
        }
    }

    const auto& categories = arContent.m_categories;
    for (auto category = categories.cbegin(); category != FUN_142571c60(&categories); ++category)
        AppendString(Categories, category->c_str());

    const auto& platforms = arContent.m_platforms;
    for (auto platform = platforms.cbegin(); platform != FUN_142571d00(&platforms); ++platform) {
        BNetPlatform converted = GetBNetPlatform(*platform);
        const auto& platformArray = Platforms;
        unsigned index = AppendSlot(Platforms);
        BNetPlatform* items = static_cast<BNetPlatform*>(platformArray.data);
        new (items + index) BNetPlatform(converted);
    }

    const auto& mods = arContent.m_requiredMods;
    for (auto mod = mods.cbegin(); mod != FUN_142571c30(&mods); ++mod)
        AppendString(RequiredMods, mod->c_str());

    const auto& requirements = arContent.m_requiredDlc;
    for (auto item = requirements.cbegin(); item != FUN_142571c90(&requirements); ++item) {
        DLC dlc = ConvertDLC(item->c_str());
        if (dlc)
            AppendValue(RequiredDLC, dlc);
    }

    if (!arContent.m_isBrief) {
        const auto& notes = arContent.m_releaseNotes;
        Reserve(ReleaseNotes, unsigned(notes.m_length));
        for (auto note = notes.cbegin(); note != FUN_142571ce0(&notes); ++note) {
            ReleaseNote releaseNote;
            releaseNote.sDescription.Set(note->m_description.c_str());
            releaseNote.sVersionName.Set(note->m_versionName.c_str());
            releaseNote.sPublished.Set(note->m_published.c_str());
            releaseNote.sUpdated.Set(note->m_updated.c_str());
            releaseNote.sId.Set(note->m_id.c_str());
            releaseNote.iVersion = note->m_version;
            unsigned index = AppendSlot(ReleaseNotes);
            if (index != UINT32_MAX)
                FUN_140b753a0(&ReleaseNotes, index, 1, releaseNote);
        }
    }
}
}
}   // namespace f4m_14256daf0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
