// src/f4staging/f4blk_142580000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <vector>

// @f4 0x1425844a0
namespace f4m_1425844a0 {
// BSModsManager::OnGetCategories
// src: PC_PDB_2019 0x1425844a0

class DynamicMemoryManagementPol {};

template <class CharT, int MaxLen, class Policy>
class BSStringT {
public:
    CharT* data;
    uint16_t size;
    uint16_t maxSize;
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    void Clear(bool freeMemory);
    bool SetAllocSize(uint32_t newSize);
    template <class U>
    uint32_t Add(U val);
};

namespace bnet {

enum BNetError : uint64_t {
    BNET_ERROR_NONE = 0
};

class HttpResponseInfo {
public:
    uint64_t pad;
};

class UgcCategory {
public:
    std::vector<char> vec; // +0x00..+0x17
    uint64_t len;          // +0x18
    char inlineBuf[0x40];  // +0x20..+0x5F
    const char* c_str() const {
        return vec.capacity() ? vec.data() : inlineBuf;
    }
};

class UgcListCategoriesResult {
public:
    std::vector<UgcCategory> vec; // +0x00..+0x17
    uint32_t count;               // +0x18
    uint32_t pad1c;               // +0x1c
    UgcCategory inlineBuf[1];     // +0x20

    const UgcCategory* Begin() const {
        return vec.empty() ? inlineBuf : vec.data();
    }
};

template <class T>
class UniquePtr {
public:
    T* ptr;
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult : int32_t {
    BNET_RESULT_OK = 0
};

BNetResult GetBNetResult(bnet::BNetError error);

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(uint64_t requestId,
                                         bnet::BNetError error,
                                         const bnet::HttpResponseInfo& responseInfo);
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    uint8_t pad[0x38];
};

template <class CallbackT>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    CallbackT callback;
};

class BSModsManager;

class BSBethesdaPlatform {
    friend class BSModsManager;
    BSAsyncRequestBase* GetRequest(uint64_t requestId) const;
public:
    bool DeleteRequest(uint64_t requestId);
};

class BSModsManager {
    BSBethesdaPlatform* platform; // +0x00
    uint64_t pad08;               // +0x08
    uint64_t pad10;               // +0x10
    uint64_t pad18;               // +0x18
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> categories; // +0x20

    void OnGetCategories(uint64_t requestId,
                         bnet::UniquePtr<bnet::UgcListCategoriesResult>&& result,
                         bnet::BNetError error,
                         const bnet::HttpResponseInfo& responseInfo);
};

} // namespace BSPlatform

struct CategoryCompare {
};

extern "C" {
    bnet::UgcCategory* FUN_142571c60(const bnet::UgcListCategoriesResult* resp);
    uint32_t FUN_1425860a0(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>* arr,
                           const CategoryCompare& comp,
                           uint32_t low,
                           uint32_t high);
    void FUN_142586200(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>* arr,
                       const CategoryCompare& comp,
                       uint32_t low,
                       uint32_t high);
}

static inline void SortCategories(
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arr,
    const CategoryCompare& comp)
{
    if (arr.size > 1) {
        uint32_t high = arr.size - 1;
        if (high != 0) {
            uint32_t pivot = FUN_1425860a0(&arr, comp, 0, high);
            if (pivot > 0) {
                FUN_142586200(&arr, comp, 0, pivot - 1);
            }
            if (pivot < arr.size - 1) {
                FUN_142586200(&arr, comp, pivot + 1, high);
            }
        }
    }
}

// Handles the GetCategories async response, updating and sorting cached categories.
// src: PC_PDB_2019 0x1425844a0
void BSPlatform::BSModsManager::OnGetCategories(
    uint64_t requestId,
    bnet::UniquePtr<bnet::UgcListCategoriesResult>&& result,
    bnet::BNetError error,
    const bnet::HttpResponseInfo& responseInfo)
{
    typedef BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CategoryArray;
    typedef std::function<void(BNetResult, uint64_t, const CategoryArray&)> CallbackType;
    typedef BSAsyncRequest<CallbackType> RequestType;

    BSBNetLogger::SubmitResponseForLogging(requestId, error, responseInfo);

    BSAsyncRequestBase* baseReq = platform->GetRequest(requestId);
    if (!baseReq) {
        return;
    }

    RequestType* req = dynamic_cast<RequestType*>(baseReq);
    if (req) {
        BNetResult bnetResult = GetBNetResult(error);
        const bnet::UgcListCategoriesResult* resp = result.ptr;
        if (resp && bnetResult == BNET_RESULT_OK) {
            categories.Clear(true);
            categories.SetAllocSize(resp->count);

            for (const bnet::UgcCategory* it = resp->Begin(); it != FUN_142571c60(resp); ++it) {
                categories.Add<const char*>(it->c_str());
            }

            SortCategories(categories, CategoryCompare());
        }

        if (req->callback) {
            req->callback(bnetResult, requestId, categories);
        }
    }

    platform->DeleteRequest(requestId);
}
}   // namespace f4m_1425844a0

// @f4 0x142584800
namespace f4m_142584800 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142584800;

struct Object_142584800
{
    int m0; // +0x0
};

void* FUN_140044040(void*, void*, int, void*);

void* FUN_142584800(void* apArg1, int apArg2, void* apArg3, void* apArg4, Object_142584800* apArg5, void* apArg6)
{
    if (apArg5 != 0)
    {
        apArg5->m0 = apArg2;
    }
    if (apArg2 == 0 && apArg6 != 0)
    {
        return FUN_140044040(apArg6, apArg4, 0, apArg4);
    }
    return apArg5;
}
}   // namespace f4m_142584800

// @f4 0x142584830
namespace f4m_142584830 {
namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSModsManager
{
public:
    void FUN_142584830(BNetResult result, uint64_t requestId, BNetResult* resultOut);
};

// Completion callback bound by BSModsManager::UpdateUGC: hands the request's result to the waiting caller.
void BSModsManager::FUN_142584830(BNetResult result, uint64_t, BNetResult* resultOut)
{
    if (resultOut)
        *resultOut = result;
}

}
}   // namespace f4m_142584830

// @f4 0x142584840
namespace f4m_142584840 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142584840;

struct Object_142584840
{
    int m0; // +0x0
};

void* FUN_14256e550(void*, void*, void*, void*);

void* FUN_142584840(void* apArg1, int apArg2, void* apArg3, void* apArg4, Object_142584840* apArg5, void* apArg6)
{
    if (apArg5 != 0)
    {
        apArg5->m0 = apArg2;
    }
    if (apArg6 != 0 && apArg2 == 0)
    {
        return FUN_14256e550(apArg6, apArg4, apArg3, apArg4);
    }
    return apArg5;
}
}   // namespace f4m_142584840

// @f4 0x142584870
namespace f4m_142584870 {
void FUN_142584870(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_142584870

// @f4 0x142584880
namespace f4m_142584880 {
void FUN_142584880(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_142584880

// @f4 0x142584890
namespace f4m_142584890 {
void FUN_142584890(void*, unsigned value, void*, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_142584890

// @f4 0x1425848b0
namespace f4m_1425848b0 {
void FUN_1425848b0(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425848b0

// @f4 0x1425848c0
namespace f4m_1425848c0 {
void FUN_1425848c0(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425848c0

// @f4 0x1425848d0
namespace f4m_1425848d0 {
void FUN_1425848d0(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425848d0

// @f4 0x1425848e0
namespace f4m_1425848e0 {
void FUN_1425848e0(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425848e0

// @f4 0x1425848f0
namespace f4m_1425848f0 {
void FUN_1425848f0(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425848f0

// @f4 0x142584900
namespace f4m_142584900 {
void FUN_142584900(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_142584900

// @f4 0x142584910
namespace f4m_142584910 {
void FUN_142584910(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_142584910

// @f4 0x142584920
namespace f4m_142584920 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentArray;

class BSModsManager
{
public:
    void FUN_142584920(BNetResult result, uint64_t requestId, const ContentArray& contents,
                       BNetResult* resultOut, ContentArray* contentsOut);
};

// Completion callback bound by BSModsManager::GetAuthoredContentList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::FUN_142584920(BNetResult result, uint64_t, const ContentArray& contents,
                                     BNetResult* resultOut, ContentArray* contentsOut)
{
    if (resultOut)
        *resultOut = result;
    if (contentsOut && result == kBNetResult_Success)
        contents.CopyTo(*contentsOut);
}

}
}   // namespace f4m_142584920

// @f4 0x142584950
namespace f4m_142584950 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentArray;

class BSModsManager
{
public:
    void FUN_142584950(BNetResult result, uint64_t requestId, const ContentArray& contents,
                       BNetResult* resultOut, ContentArray* contentsOut);
};

// Completion callback bound by BSModsManager::GetSubscribedContentList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::FUN_142584950(BNetResult result, uint64_t, const ContentArray& contents,
                                     BNetResult* resultOut, ContentArray* contentsOut)
{
    if (resultOut)
        *resultOut = result;
    if (contentsOut && result == kBNetResult_Success)
        contents.CopyTo(*contentsOut);
}

}
}   // namespace f4m_142584950

// @f4 0x142584980
namespace f4m_142584980 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentArray;

class BSModsManager
{
public:
    void FUN_142584980(BNetResult result, uint64_t requestId, const ContentArray& contents,
                       BNetResult* resultOut, ContentArray* contentsOut);
};

// Completion callback bound by BSModsManager::GetFollowedContentList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::FUN_142584980(BNetResult result, uint64_t, const ContentArray& contents,
                                     BNetResult* resultOut, ContentArray* contentsOut)
{
    if (resultOut)
        *resultOut = result;
    if (contentsOut && result == kBNetResult_Success)
        contents.CopyTo(*contentsOut);
}

}
}   // namespace f4m_142584980

// @f4 0x1425849b0
namespace f4m_1425849b0 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentArray;

class BSModsManager
{
public:
    void FUN_1425849b0(BNetResult result, uint64_t requestId, const ContentArray& contents,
                       BNetResult* resultOut, ContentArray* contentsOut);
};

// Completion callback bound by BSModsManager::GetFeaturedContentList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::FUN_1425849b0(BNetResult result, uint64_t, const ContentArray& contents,
                                     BNetResult* resultOut, ContentArray* contentsOut)
{
    if (resultOut)
        *resultOut = result;
    if (contentsOut && result == kBNetResult_Success)
        contents.CopyTo(*contentsOut);
}

}
}   // namespace f4m_1425849b0

// @f4 0x1425849e0
namespace f4m_1425849e0 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentArray;

class BSModsManager
{
public:
    void FUN_1425849e0(BNetResult result, uint64_t requestId, const ContentArray& contents,
                       BNetResult* resultOut, ContentArray* contentsOut);
};

// Completion callback bound by BSModsManager::SearchContent: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::FUN_1425849e0(BNetResult result, uint64_t, const ContentArray& contents,
                                     BNetResult* resultOut, ContentArray* contentsOut)
{
    if (resultOut)
        *resultOut = result;
    if (contentsOut && result == kBNetResult_Success)
        contents.CopyTo(*contentsOut);
}

}
}   // namespace f4m_1425849e0

// @f4 0x142584a10
namespace f4m_142584a10 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

class DynamicMemoryManagementPol;
template <class CharType, int FixedLength, class MemoryPolicy>
class BSStringT;
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

typedef BSTArray<BSString, BSTArrayHeapAllocator> NameArray;

class BSModsManager
{
public:
    void FUN_142584a10(BNetResult result, uint64_t requestId, const NameArray& categories,
                       BNetResult* resultOut, NameArray* categoriesOut);
};

// Completion callback bound by BSModsManager::GetCategoriesList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::FUN_142584a10(BNetResult result, uint64_t, const NameArray& categories,
                                     BNetResult* resultOut, NameArray* categoriesOut)
{
    if (resultOut)
        *resultOut = result;
    if (categoriesOut && result == kBNetResult_Success)
        categories.CopyTo(*categoriesOut);
}

}
}   // namespace f4m_142584a10

// @f4 0x142584a40
namespace f4m_142584a40 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

class DynamicMemoryManagementPol;
template <class CharType, int FixedLength, class MemoryPolicy>
class BSStringT;
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

typedef BSTArray<BSString, BSTArrayHeapAllocator> NameArray;

class BSModsManager
{
public:
    void FUN_142584a40(BNetResult result, uint64_t requestId, const NameArray& blacklist,
                       BNetResult* resultOut, NameArray* blacklistOut);
};

// Completion callback bound by BSModsManager::GetBlacklist: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::FUN_142584a40(BNetResult result, uint64_t, const NameArray& blacklist,
                                     BNetResult* resultOut, NameArray* blacklistOut)
{
    if (resultOut)
        *resultOut = result;
    if (blacklistOut && result == kBNetResult_Success)
        blacklist.CopyTo(*blacklistOut);
}

}
}   // namespace f4m_142584a40

// @f4 0x142584c30
namespace f4m_142584c30 {
void FUN_142594df0(void* pString, const char* text);
void FUN_142594780(void* pString, const char* text);
void FUN_142594930(void* pString, const char* text);
const char* FUN_1425acaf0(int language);
void FUN_14258aa10(void* pVector, void* first, void* last);

namespace std {

// src: PDB 1.10.155
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
    ~_Container_base0();
};

}  // namespace std

namespace bnet {
namespace _impl {

// src: PDB 1.10.155
class StdAllocator
{
};

// src: PDB 1.10.155
template <unsigned int Size, unsigned int FlagA, unsigned int FlagB, class Allocator,
          void(__cdecl* AppendFn)(void*, const char*)>
class FixedString : public std::_Container_base0
{
public:
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;
    unsigned __int64 m_length;
    unsigned char m_buffer[Size];

    FixedString()
    {
        Init();
    }

    FixedString(const char* text)
    {
        Init();
        AppendFn(this, text);
    }

    ~FixedString()
    {
        _Orphan_all();
    }

private:
    void Init()
    {
        _Myfirst = nullptr;
        _Mylast = nullptr;
        _Myend = nullptr;
        m_length = 0;
        m_buffer[0] = 0;
        _Orphan_all();
        _Mylast = _Myfirst;
    }
};

// src: PDB 1.10.155
struct PlatformRange
{
    void* first;
    void* last;
};

// src: PDB 1.10.155
template <class T, unsigned int Capacity, unsigned int FlagA, class Allocator>
class FixedVector : public std::_Container_base0
{
public:
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;
    unsigned __int64 m_size;
    unsigned char m_buffer[Capacity * sizeof(T)];

    FixedVector()
    {
        Init();
    }

    FixedVector(PlatformRange range)
    {
        Init();
        FUN_14258aa10(this, range.first, range.last);
    }

    ~FixedVector()
    {
        _Myfirst = nullptr;
    }

private:
    void Init()
    {
        _Myfirst = nullptr;
        _Mylast = nullptr;
        _Myend = nullptr;
        m_size = 0;
    }
};

}  // namespace _impl

// src: PDB 1.10.155
enum Platform
{
};

}  // namespace bnet

typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator, FUN_142594df0> TitleString;
typedef bnet::_impl::FixedString<512, 1, 0, bnet::_impl::StdAllocator, FUN_142594780> DescriptionString;
typedef bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator, nullptr> NotesString;
typedef bnet::_impl::FixedString<50, 1, 1, bnet::_impl::StdAllocator, FUN_142594930> LanguageString;
typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator, nullptr> ProductNameString;
typedef bnet::_impl::FixedString<96, 1, 1, bnet::_impl::StdAllocator, nullptr> AuthorEmailString;
typedef bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator, nullptr>, 40, 1, bnet::_impl::StdAllocator> CategoryVector;
typedef bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator> PlatformVector;
typedef bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator, nullptr>, 16, 1, bnet::_impl::StdAllocator> RequiredModVector;
typedef bnet::_impl::FixedVector<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator, nullptr>, 16, 1, bnet::_impl::StdAllocator> RequiredDlcVector;

namespace bnet {

// src: PDB 1.10.155
template <class T, int N>
class Optional
{
public:
    unsigned char m_unused;
    bool m_hasData;

    Optional() : m_hasData(false)
    {
    }
};

// src: PDB 1.10.155
class UgcCreationInfo
{
public:
    TitleString m_title;
    DescriptionString m_description;
    bool m_notesSet;
    NotesString m_notes;
    CategoryVector m_categories;
    bool m_langSet;
    LanguageString m_lang;
    bool m_productNameSet;
    ProductNameString m_productName;
    PlatformVector m_platforms;
    RequiredModVector m_requiredMods;
    RequiredDlcVector m_requiredDlcs;
    Optional<bool, 1> m_wip;
    Optional<bool, 1> m_cc_isCreationClubContent;
    Optional<bool, 1> m_isBundle;
    AuthorEmailString m_cc_authorEmail;

    UgcCreationInfo(const char* title, const char* description, PlatformVector& platforms);  // src: PC_PDB_2019 0x142584c30
};

// src: PDB 1.10.155
inline _impl::PlatformRange GetPlatformRange(PlatformVector& platforms)
{
    Platform* first = (Platform*)platforms._Myfirst;
    Platform* last = (Platform*)platforms._Mylast;
    Platform* end;
    if (first != last)
    {
        end = &first[platforms.m_size];
    }
    else
    {
        end = (Platform*)&platforms.m_buffer[4 * platforms.m_size];
    }
    if (first == last)
    {
        first = (Platform*)platforms.m_buffer;
    }
    _impl::PlatformRange range = { first, end };
    return range;
}

UgcCreationInfo::UgcCreationInfo(const char* title, const char* description, PlatformVector& platforms)
    : m_title(title),
      m_description(description),
      m_notesSet(false),
      m_categories(),
      m_langSet(false),
      m_lang(FUN_1425acaf0(2)),
      m_productNameSet(false),
      m_platforms(GetPlatformRange(platforms)),
      m_requiredMods(),
      m_requiredDlcs(),
      m_wip(),
      m_cc_isCreationClubContent(),
      m_isBundle(),
      m_cc_authorEmail()
{
}

}  // namespace bnet
}   // namespace f4m_142584c30
