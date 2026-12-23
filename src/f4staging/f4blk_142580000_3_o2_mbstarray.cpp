// src/f4staging/f4blk_142580000_3_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <vector>
#include <string.h>

// @f4 0x142583a70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142583a70 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142583a70
// BSPlatform::BSModsManager::OnGetSubscribedContentList

namespace bnet {
enum BNetError : uint64_t { Success };
class HttpResponseInfo;
class User {
public:
    const char* FUN_1425dfa30() const;
};

template <class T>
class UniquePtr {
public:
    T* m_ptr;
    void (*m_deleter)(T*);
};

template <size_t N>
struct FixedString {
    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];

    const char* c_str() const
    {
        return m_dynamicBuffer.capacity() ? m_dynamicBuffer.data() : m_buffer;
    }
};

template <class T, size_t Bytes>
struct FixedVector : std::vector<T> {
    size_t m_size;
    unsigned char m_buffer[Bytes];

    const T* begin() const
    {
        return this->empty() ? reinterpret_cast<const T*>(m_buffer) : this->data();
    }

    const T* end() const
    {
        if (!this->empty())
            return this->data() + m_size;
        return reinterpret_cast<const T*>(m_buffer) + m_size;
    }
};

class MediaImage;
class MediaLink;
class UgcReleaseNote;
namespace VCCS { class Price; }
enum Platform : int;

class UgcContent {
public:
    FixedString<10> m_contentId;
    FixedString<128> m_name;
    FixedString<512> m_description;
    FixedString<128> m_product;
    FixedString<33> m_published;
    FixedString<33> m_updated;
    FixedVector<FixedString<64>, 40 * sizeof(FixedString<64>)> m_categories;
    FixedVector<FixedString<10>, 16 * sizeof(FixedString<10>)> m_requiredMods;
    FixedVector<FixedString<128>, 16 * sizeof(FixedString<128>)> m_requiredDlc;
    FixedString<50> m_language;
    FixedVector<Platform, 10 * sizeof(Platform)> m_platforms;
    int m_entitlementId;
    FixedString<40> m_authorId;
    FixedString<64> m_username;
    int m_projectId;
    int m_branchId;
    int m_version;
    uint64_t m_fileSize;
    FixedString<256> m_urlPreview;
    uint64_t m_previewSize;
    int m_viewCount;
    int m_followerCount;
    int m_likeCount;
    float m_rating;
    int m_ratingCount;
    bool m_isPublished;
    bool m_isSubscribed;
    bool m_isPublic;
    bool m_canBeMarkedPublic;
    FixedString<33> m_canBeMarkedPublicDate;
    bool m_isWip;
    int m_downloadCount;
    int m_weekDownloadCount;
    bool m_isBrief;
    FixedVector<MediaImage, 0x3160> m_mediaImages;
    FixedVector<MediaLink, 0x1180> m_mediaLinks;
    FixedVector<UgcReleaseNote, 0x1fe0> m_releaseNotes;
    FixedVector<Platform, 10 * sizeof(Platform)> m_publicPlatforms;
    FixedVector<Platform, 10 * sizeof(Platform)> m_privatePlatforms;
    bool m_cc_isCreationClubContent;
    int m_cc_catalogItemId;
    FixedVector<VCCS::Price, 0x3880> m_priceList;
    bool m_isBundle;
};
static_assert(sizeof(UgcContent) == 0xbfe0, "UGC element stride");

class UgcPagedContentListResult {
public:
    UniquePtr<FixedVector<UgcContent, 25 * sizeof(UgcContent)> > m_ugcContents;
};
}

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    uint32_t Add(T&& item);
    void clear()
    {
        if (this->data) {
            if (this->size) {
                T* p = static_cast<T*>(this->data);
                for (size_t i = this->size; i != 0; --i, ++p)
                    p->~T();
            }
            this->Deallocate();
            this->size = 0;
        }
    }
    ~BSTArray() { clear(); }
    BSTArray() {}
};

namespace BSPlatform {
enum BNetResult { BNET_SUCCESS };

BNetResult GetBNetResult(bnet::BNetError e);

struct ContentString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct BNetImage {
    ContentString sImageURL;
    uint64_t uiImageSize;
};

enum BNetPlatform : int;

class BSUserContent {
public:
    BSUserContent(const bnet::UgcContent& content);
    ~BSUserContent();
    enum DLC : int;
    class ReleaseNote;
    bool bIsBrief;
    ContentString sTitle, sDescription, sAuthorName, sAuthorId, sContentId;
    int iContentId, iEntitlementId;
    bool bIsPublished, bIsPublic, bIsWIP;
    ContentString sLastUpdated;
    int iProjectId, iBranchId, iVersion;
    uint64_t uiFileSize;
    float fRating;
    int iRatingCount, iViewCount, iLikeCount, iFollowerCount;
    int iTotalDownloadCount, iWeekDownloadCount;
    BNetImage PreviewImage;
    BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
    BSTArray<BNetPlatform, BSTArrayHeapAllocator> Platforms;
    BSTArray<ContentString, BSTArrayHeapAllocator> Categories, RequiredMods;
    BSTArray<DLC, BSTArrayHeapAllocator> RequiredDLC;
    BSTArray<ReleaseNote, BSTArrayHeapAllocator> ReleaseNotes;
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    struct {
        void* m_observable;
        bnet::BNetError m_terminationState;
        void* m_mutex;
        uint64_t m_operationId;
    } asyncProxy;
    int64_t iCreateTime;
    const char* sName;
    uint32_t uNameCrc32;
};

template <class F>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    F callback;     // +0x40
};

class BSBethesdaPlatform;

class BSBNetAccountManager {
public:
    const bnet::User& GetBNetUser() const { return *upUser.m_ptr; }
    bool IsLoggedIn(bool b) const;
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

class BSModsManager;

class BSBethesdaPlatform {
    friend class BSModsManager;
    BSAsyncRequestBase* GetRequest(uint64_t id) const;
public:
    virtual ~BSBethesdaPlatform();
    bool DeleteRequest(uint64_t id);
    struct SingletonBase {} singleton;
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
};

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(uint64_t id, bnet::BNetError e, const bnet::HttpResponseInfo& r);
};

}

bool BSstrempty(const char* s);
extern const char DAT_142c4bb83;

namespace BSPlatform {

class BSModsManager {
private:
    static bool IsValidForCurrentPlatform(const bnet::UgcContent& c);
    void OnGetSubscribedContentList(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
};

void BSModsManager::OnGetSubscribedContentList(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Callback;
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
    if (pRequest) {
        BSAsyncRequest<Callback>* pAsync = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
        if (pAsync) {
            BNetResult result = GetBNetResult(aeErrorCode);
            BSTArray<BSUserContent, BSTArrayHeapAllocator> contentList;
            if (result == BNET_SUCCESS && aspResult.m_ptr && aspResult.m_ptr->m_ugcContents.m_ptr) {
                const char* user = pAccountManager->IsLoggedIn(true) ? pAccountManager->GetBNetUser().FUN_1425dfa30() : &DAT_142c4bb83;
                for (const bnet::UgcContent* it = aspResult.m_ptr->m_ugcContents.m_ptr->begin(); it != aspResult.m_ptr->m_ugcContents.m_ptr->end(); ++it) {
                    if (!pParent->bEditor && !IsValidForCurrentPlatform(*it))
                        continue;
                    if (!it->m_isPublic) {
                        if (BSstrempty(user))
                            continue;
                        const char* name = it->m_username.c_str();
                        if (strcmp(name, user) != 0)
                            continue;
                    }
                    contentList.Add(BSUserContent(*it));
                }
            }
            if (pAsync->callback)
                pAsync->callback(result, aOperationId, contentList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}
}   // namespace f4m_142583a70
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142583d00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142583d00 {
// twin propagate: copied from matched 0x142583a70 (byte-identical normalised body), references renamed positionally
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142583a70
// BSPlatform::BSModsManager::OnGetFollowedContentList

namespace bnet {
enum BNetError : uint64_t { Success };
class HttpResponseInfo;
class User {
public:
    const char* FUN_1425dfa30() const;
};

template <class T>
class UniquePtr {
public:
    T* m_ptr;
    void (*m_deleter)(T*);
};

template <size_t N>
struct FixedString {
    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];

    const char* c_str() const
    {
        return m_dynamicBuffer.capacity() ? m_dynamicBuffer.data() : m_buffer;
    }
};

template <class T, size_t Bytes>
struct FixedVector : std::vector<T> {
    size_t m_size;
    unsigned char m_buffer[Bytes];

    const T* begin() const
    {
        return this->empty() ? reinterpret_cast<const T*>(m_buffer) : this->data();
    }

    const T* end() const
    {
        if (!this->empty())
            return this->data() + m_size;
        return reinterpret_cast<const T*>(m_buffer) + m_size;
    }
};

class MediaImage;
class MediaLink;
class UgcReleaseNote;
namespace VCCS { class Price; }
enum Platform : int;

class UgcContent {
public:
    FixedString<10> m_contentId;
    FixedString<128> m_name;
    FixedString<512> m_description;
    FixedString<128> m_product;
    FixedString<33> m_published;
    FixedString<33> m_updated;
    FixedVector<FixedString<64>, 40 * sizeof(FixedString<64>)> m_categories;
    FixedVector<FixedString<10>, 16 * sizeof(FixedString<10>)> m_requiredMods;
    FixedVector<FixedString<128>, 16 * sizeof(FixedString<128>)> m_requiredDlc;
    FixedString<50> m_language;
    FixedVector<Platform, 10 * sizeof(Platform)> m_platforms;
    int m_entitlementId;
    FixedString<40> m_authorId;
    FixedString<64> m_username;
    int m_projectId;
    int m_branchId;
    int m_version;
    uint64_t m_fileSize;
    FixedString<256> m_urlPreview;
    uint64_t m_previewSize;
    int m_viewCount;
    int m_followerCount;
    int m_likeCount;
    float m_rating;
    int m_ratingCount;
    bool m_isPublished;
    bool m_isSubscribed;
    bool m_isPublic;
    bool m_canBeMarkedPublic;
    FixedString<33> m_canBeMarkedPublicDate;
    bool m_isWip;
    int m_downloadCount;
    int m_weekDownloadCount;
    bool m_isBrief;
    FixedVector<MediaImage, 0x3160> m_mediaImages;
    FixedVector<MediaLink, 0x1180> m_mediaLinks;
    FixedVector<UgcReleaseNote, 0x1fe0> m_releaseNotes;
    FixedVector<Platform, 10 * sizeof(Platform)> m_publicPlatforms;
    FixedVector<Platform, 10 * sizeof(Platform)> m_privatePlatforms;
    bool m_cc_isCreationClubContent;
    int m_cc_catalogItemId;
    FixedVector<VCCS::Price, 0x3880> m_priceList;
    bool m_isBundle;
};
static_assert(sizeof(UgcContent) == 0xbfe0, "UGC element stride");

class UgcPagedContentListResult {
public:
    UniquePtr<FixedVector<UgcContent, 25 * sizeof(UgcContent)> > m_ugcContents;
};
}

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    uint32_t Add(T&& item);
    void clear()
    {
        if (this->data) {
            if (this->size) {
                T* p = static_cast<T*>(this->data);
                for (size_t i = this->size; i != 0; --i, ++p)
                    p->~T();
            }
            this->Deallocate();
            this->size = 0;
        }
    }
    ~BSTArray() { clear(); }
    BSTArray() {}
};

namespace BSPlatform {
enum BNetResult { BNET_SUCCESS };

BNetResult GetBNetResult(bnet::BNetError e);

struct ContentString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct BNetImage {
    ContentString sImageURL;
    uint64_t uiImageSize;
};

enum BNetPlatform : int;

class BSUserContent {
public:
    BSUserContent(const bnet::UgcContent& content);
    ~BSUserContent();
    enum DLC : int;
    class ReleaseNote;
    bool bIsBrief;
    ContentString sTitle, sDescription, sAuthorName, sAuthorId, sContentId;
    int iContentId, iEntitlementId;
    bool bIsPublished, bIsPublic, bIsWIP;
    ContentString sLastUpdated;
    int iProjectId, iBranchId, iVersion;
    uint64_t uiFileSize;
    float fRating;
    int iRatingCount, iViewCount, iLikeCount, iFollowerCount;
    int iTotalDownloadCount, iWeekDownloadCount;
    BNetImage PreviewImage;
    BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
    BSTArray<BNetPlatform, BSTArrayHeapAllocator> Platforms;
    BSTArray<ContentString, BSTArrayHeapAllocator> Categories, RequiredMods;
    BSTArray<DLC, BSTArrayHeapAllocator> RequiredDLC;
    BSTArray<ReleaseNote, BSTArrayHeapAllocator> ReleaseNotes;
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    struct {
        void* m_observable;
        bnet::BNetError m_terminationState;
        void* m_mutex;
        uint64_t m_operationId;
    } asyncProxy;
    int64_t iCreateTime;
    const char* sName;
    uint32_t uNameCrc32;
};

template <class F>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    F callback;     // +0x40
};

class BSBethesdaPlatform;

class BSBNetAccountManager {
public:
    const bnet::User& GetBNetUser() const { return *upUser.m_ptr; }
    bool IsLoggedIn(bool b) const;
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

class BSModsManager;

class BSBethesdaPlatform {
    friend class BSModsManager;
    BSAsyncRequestBase* GetRequest(uint64_t id) const;
public:
    virtual ~BSBethesdaPlatform();
    bool DeleteRequest(uint64_t id);
    struct SingletonBase {} singleton;
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
};

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(uint64_t id, bnet::BNetError e, const bnet::HttpResponseInfo& r);
};

}

bool BSstrempty(const char* s);
extern const char DAT_142c4bb83;

namespace BSPlatform {

class BSModsManager {
private:
    static bool IsValidForCurrentPlatform(const bnet::UgcContent& c);
    void OnGetFollowedContentList(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
};

void BSModsManager::OnGetFollowedContentList(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Callback;
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
    if (pRequest) {
        BSAsyncRequest<Callback>* pAsync = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
        if (pAsync) {
            BNetResult result = GetBNetResult(aeErrorCode);
            BSTArray<BSUserContent, BSTArrayHeapAllocator> contentList;
            if (result == BNET_SUCCESS && aspResult.m_ptr && aspResult.m_ptr->m_ugcContents.m_ptr) {
                const char* user = pAccountManager->IsLoggedIn(true) ? pAccountManager->GetBNetUser().FUN_1425dfa30() : &DAT_142c4bb83;
                for (const bnet::UgcContent* it = aspResult.m_ptr->m_ugcContents.m_ptr->begin(); it != aspResult.m_ptr->m_ugcContents.m_ptr->end(); ++it) {
                    if (!pParent->bEditor && !IsValidForCurrentPlatform(*it))
                        continue;
                    if (!it->m_isPublic) {
                        if (BSstrempty(user))
                            continue;
                        const char* name = it->m_username.c_str();
                        if (strcmp(name, user) != 0)
                            continue;
                    }
                    contentList.Add(BSUserContent(*it));
                }
            }
            if (pAsync->callback)
                pAsync->callback(result, aOperationId, contentList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}
}   // namespace f4m_142583d00
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142583f90
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142583f90 {
#define BSTARRAY_SPECIAL_MEMBERS

bool BSstrempty(const char* apStr);

template <class T, int N, class AllocPolicy>
class BSStringT;

class DynamicMemoryManagementPol;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            if (this->size != 0) {
                T* item = static_cast<T*>(this->data);
                for (size_t i = this->size; i > 0; --i) {
                    item->~T();
                    ++item;
                }
            }
            Allocator::Deallocate();
            this->size = 0;
        }
    }

    uint32_t Add(T&& arItem);
};

namespace bnet {
    enum BNetError : __int64 {
        BNetError_None = 0
    };

    class HttpResponseInfo;

    namespace _impl {
        template <class T>
        class StdAllocator {
        public:
            typedef T value_type;
            typedef T* pointer;
            typedef const T* const_pointer;
            typedef T& reference;
            typedef const T& const_reference;
            typedef size_t size_type;
            typedef ptrdiff_t difference_type;

            template <class U>
            struct rebind {
                typedef StdAllocator<U> other;
            };

            StdAllocator() {}
            template <class U>
            StdAllocator(const StdAllocator<U>&) {}

            pointer allocate(size_type n) { return static_cast<pointer>(::operator new(n * sizeof(T))); }
            void deallocate(pointer p, size_type) { ::operator delete(p); }
            void construct(pointer p, const T& val) { ::new (static_cast<void*>(p)) T(val); }
            void destroy(pointer p) { p->~T(); }
        };

        template <int N, int A, int B, class Alloc>
        class FixedString {
        public:
            const char* c_str() const {
                return (m_heap.capacity() != 0) ? m_heap.data() : m_inlineBuffer;
            }

            std::vector<char, Alloc> m_heap;
            size_t m_size;
            char m_inlineBuffer[N];
        };

        template <class T, int N, int A, class Alloc>
        class FixedVector {
        public:
            const T* begin() const {
                return (!m_heap.empty()) ? m_heap.data() : m_inlineBuffer;
            }

            const T* end() const {
                const T* p = m_heap.data();
                const size_t n = m_size;
                return (!m_heap.empty()) ? (p + n) : (m_inlineBuffer + n);
            }

            std::vector<T, Alloc> m_heap;
            size_t m_size;
            T m_inlineBuffer[N];
        };
    }

    template <class T>
    class UniquePtr {
    public:
        T* Get() const { return m_ptr; }
        T* operator->() const { return m_ptr; }
        operator bool() const { return m_ptr != 0; }

        T* m_ptr;
        void (*m_deleter)(T*);
    };

    class UgcContent {
    public:
        uint8_t contentPrefix[0x2170];
        _impl::FixedString<384, 1, 1, _impl::StdAllocator<char> > authorName;
        uint8_t middleFields[0x2326 - (0x2170 + 0x20 + 384)];
        bool bPublished;
        uint8_t trailingFields[0xbfe0 - 0x2327];
    };
}

namespace BSPlatform {
    enum BNetResult {
        BNetResult_Success = 0
    };

    class BSUserContent {
    public:
        BSUserContent(const bnet::UgcContent& arContent);
        ~BSUserContent();

        uint8_t contentData[0x158];
    };

    class BSAsyncRequestBase {
    public:
        virtual ~BSAsyncRequestBase();

        uint8_t requestState[0x38];
    };

    template <class CallbackT>
    class BSAsyncRequest : public BSAsyncRequestBase {
    public:
        CallbackT callback;
    };

    class BSModsManager;

    class BSBethesdaPlatform {
        friend class BSModsManager;
    private:
        BSAsyncRequestBase* GetRequest(unsigned __int64 aOperationId) const;
    public:
        bool DeleteRequest(unsigned __int64 aOperationId);

        uint8_t platformHeader[0xb];
        bool bIgnorePlatformCheck;
    };

    class BSBNetSession {
    public:
        const char* FUN_1425dfa30() const;
    };

    class BSBNetAccountManager {
    public:
        bool IsLoggedIn(bool abCheckSession) const;
        BSBNetSession* GetSession() const { return pSessionData; }

        uint8_t accountHeader[0x10];
        BSBNetSession* pSessionData;
    };

    class BSBNetLogger {
    public:
        static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
    };

    BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

    class BSModsManager {
    private:
        static bool IsValidForCurrentPlatform(const bnet::UgcContent& arContent);
        void OnGetFeaturedContentList(
            unsigned __int64 aOperationId,
            bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aspResult,
            bnet::BNetError aeErrorCode,
            const bnet::HttpResponseInfo& arHttpResponseInfo);

    public:
        BSBethesdaPlatform* pParent;
        BSBNetAccountManager* pAccountManager;
        unsigned __int64 uiUploadBufferSize;
        unsigned __int64 uiDownloadBufferSize;
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CachedCategories;
    };
}

// src: PC_PDB_2019 0x142583f90
void BSPlatform::BSModsManager::OnGetFeaturedContentList(
    unsigned __int64 aOperationId,
    bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aspResult,
    bnet::BNetError aeErrorCode,
    bnet::HttpResponseInfo const& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase* pBaseRequest = pParent->GetRequest(aOperationId);
    if (!pBaseRequest) {
        return;
    }

    typedef BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> > FeaturedContentRequest;
    FeaturedContentRequest* pRequest = dynamic_cast<FeaturedContentRequest*>(pBaseRequest);
    if (pRequest) {
        BNetResult eResult = GetBNetResult(aeErrorCode);
        BSTArray<BSUserContent, BSTArrayHeapAllocator> contentList;

        if (aspResult && eResult == BNetResult_Success) {
            const char* pCurrentUser = pAccountManager->IsLoggedIn(true) ? pAccountManager->GetSession()->FUN_1425dfa30() : "";
            for (const bnet::UgcContent* it = aspResult->begin(); it != aspResult->end(); ++it) {
                if (!pParent->bIgnorePlatformCheck && !IsValidForCurrentPlatform(*it)) {
                    continue;
                }
                if (!it->bPublished && (BSstrempty(pCurrentUser) || strcmp(it->authorName.c_str(), pCurrentUser) != 0)) {
                    continue;
                }
                contentList.Add(BSUserContent(*it));
            }
        }

        if (pRequest->callback) {
            pRequest->callback(eResult, aOperationId, contentList);
        }
    }

    pParent->DeleteRequest(aOperationId);
}
}   // namespace f4m_142583f90
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
