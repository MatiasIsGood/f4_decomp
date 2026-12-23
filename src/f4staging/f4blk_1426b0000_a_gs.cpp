// src/f4staging/f4blk_1426b0000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x1426ba070
namespace f4m_1426ba070 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_142684860(Url* url, const char* segment);
extern const char DAT_142c4c18c[];

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

extern void (*DAT_1465a34c0)(void*);

// A number formatted as text.
struct NumberText
{
    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[16];

    NumberText() : first(nullptr), limit(nullptr), length(0)
    {
        local[0] = 0;
        last = first;
    }
    ~NumberText()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* Data() const { return limit - first ? first : local; }
    NumberText& FUN_142696df0(const char* format, ...);
};

namespace bnet
{
class LegalUtil
{
public:
    static Url GenerateAcceptUrl(const char* basePath, int documentId);
};
}

// src: PDB 1.10.155 0x1426ba070
Url bnet::LegalUtil::GenerateAcceptUrl(const char* basePath, int documentId)
{
    Url url(basePath);
    NumberText number;
    number.FUN_142696df0(DAT_142c4c18c, documentId);
    FUN_142684860(&url, number.Data());
    return url;
}
}   // namespace f4m_1426ba070

// @f4 0x1426ba130
namespace f4m_1426ba130 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

namespace _detail {

// The heap part of a FixedString: it frees the block the characters moved to once they outgrew the buffer.
template <class T, class Allocator>
class FixedStringStorage {
public:
    FixedStringStorage() : pBegin(0), pCapacity(0) {}
    ~FixedStringStorage() {
        if (pBegin)
            DAT_1465a34c0(pBegin);
    }

protected:
    T* pBegin;
    T* pEnd;
    T* pCapacity;
};

// src: the shared map's FixedString<char,32,1,1,StdAllocator<char> >::Append.
template <class T, int N, int A, int B, class Allocator>
class FixedString : public FixedStringStorage<T, Allocator> {
public:
    explicit FixedString(const T* apText) {
        Clear();
        Append(apText);
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        this->pEnd = this->pBegin;
    }

private:
    void Append(const T* apText);

    unsigned __int64 uiLength;
    T acBuffer[N];
};

}  // namespace _detail
}  // namespace _impl

namespace Legal {

// A document format name held in a fixed-size string.
class DocumentFormat {
public:
    explicit DocumentFormat(const char* customFormat)
        : m_format(customFormat) {}

private:
    _impl::_detail::FixedString<char, 32, 1, 1, _impl::StdAllocator<char> > m_format;
};

}  // namespace Legal

enum Platform {
    PlatformNone
};

enum Country {
    CountryNone
};

enum Language {
    LanguageNone
};

// The result handed back: a built url with its length and capacity.
class Url {
public:
    ~Url();

    void* pData;
    unsigned __int64 uiSize;
    unsigned __int64 uiCapacity;
};

// The account's global settings: whether a default document format is in use, and the language.
class GlobalInfo {
};

class LegalUtil {
public:
    static Url GenerateListRequiredUrl(const GlobalInfo& arInfo, const char* apSource, Platform aiPlatform,
                                       Country aiCountry);
};

}  // namespace bnet

bool FUN_14264bd20(const bnet::GlobalInfo* apInfo);         // whether a default document format is in use
const char* FUN_14264bb50(const bnet::GlobalInfo* apInfo);   // the default document format
int FUN_14264bbd0(const bnet::GlobalInfo* apInfo);           // the account's language
const char* FUN_1425acaf0(int aiLanguage);                   // the language's code
bnet::Url FUN_1426ba3f0(const char* apSource, int aiPlatform, const char* apLanguage,
                        const bnet::Legal::DocumentFormat& arFormat, int aiCountry);
bnet::Url FUN_1426ba450(const char* apSource, int aiPlatform, const char* apLanguage, int aiCountry);

// src: PDB 1.10.155 0x1426ba130
bnet::Url bnet::LegalUtil::GenerateListRequiredUrl(const GlobalInfo& arInfo, const char* apSource,
                                                   Platform aiPlatform, Country aiCountry) {
    if (FUN_14264bd20(&arInfo)) {
        bnet::Legal::DocumentFormat format(FUN_14264bb50(&arInfo));
        const char* language = FUN_1425acaf0(FUN_14264bbd0(&arInfo));
        return FUN_1426ba3f0(apSource, (int)aiPlatform, language, format, (int)aiCountry);
    }
    const char* language = FUN_1425acaf0(FUN_14264bbd0(&arInfo));
    return FUN_1426ba450(apSource, (int)aiPlatform, language, (int)aiCountry);
}
}   // namespace f4m_1426ba130

// @f4 0x1426ba250
namespace f4m_1426ba250 {
extern int RemapCodes8And11(int language);

namespace bnet {
extern void (*DAT_1465a34c0)(void*);

namespace _impl {
template <class T> class StdAllocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef StdAllocator<U> other; };
    void deallocate(T* data, size_t) { DAT_1465a34c0(data); }
    T* allocate(size_t);
};
namespace _detail {
template<class Char, size_t Capacity, int Grow, int Flags, class Allocator>
class FixedString {
public:
    FixedString(const Char* text) : length(0) {
        buffer[0] = 0;
        overflow.clear();
        Append(text);
    }
private:
    void Append(const Char* text);
    std::vector<Char, Allocator> overflow;
    size_t length;
    Char buffer[Capacity];
};
}
}

typedef _impl::_detail::FixedString<char, 32, 1, 1, _impl::StdAllocator<char> > FormatString;
namespace Legal {
class DocumentFormat {
public:
    DocumentFormat(const char* text) : name(text) {}
    FormatString name;
};
}
class Url {
public:
    ~Url();
private:
    _impl::_detail::FixedString<char, 4000, 1, 1, _impl::StdAllocator<char> > text;
    bool hasParameters;
    char separator;
};
class ClientContext;
enum Platform : int;
enum Country : int;
extern bool FUN_14264bd20(const ClientContext* context);
extern const char* FUN_14264bb50(const ClientContext* context);
extern const char* FUN_1425acaf0(int language);
extern Url FUN_1426ba3f0(const char* path, Platform platform, const char* language,
                         const Legal::DocumentFormat& format, Country country);
extern Url FUN_1426ba450(const char* path, Platform platform, const char* language, Country country);

Url FUN_1426ba250(const ClientContext* context, const char* path, Platform platform, int language, Country country)
{
    if (FUN_14264bd20(context)) {
        Legal::DocumentFormat format(FUN_14264bb50(context));
        const char* locale = FUN_1425acaf0(RemapCodes8And11(language));
        return FUN_1426ba3f0(path, platform, locale, format, country);
    }
    const char* locale = FUN_1425acaf0(RemapCodes8And11(language));
    return FUN_1426ba450(path, platform, locale, country);
}
}
}   // namespace f4m_1426ba250

// @f4 0x1426baf50
namespace f4m_1426baf50 {
// Heap allocation hook of the battle.net client code.
extern void* (__cdecl* DAT_1465a34b8)(unsigned __int64);
extern char DAT_1466a4cf0;

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    enum BNetError : unsigned __int64;

    // Owning pointer: the object plus the function that frees it.
    template <class T>
    class UniquePtr
    {
    public:
        T* pObject;                    // 0x00
        void (*pDeleter)(void*);       // 0x08

        UniquePtr() : pObject(0), pDeleter(0) {}

        ~UniquePtr()
        {
            if (pDeleter)
                pDeleter(pObject);
            pObject = 0;
        }

        UniquePtr& operator=(UniquePtr&& arOther)
        {
            void (*pOldDeleter)(void*) = pDeleter;
            pDeleter = arOther.pDeleter;
            arOther.pDeleter = pOldDeleter;
            T* pOldObject = pObject;
            pObject = arOther.pObject;
            arOther.pObject = pOldObject;
            if (arOther.pDeleter)
                arOther.pDeleter(arOther.pObject);
            arOther.pObject = 0;
            return *this;
        }
    };

    // Text with a 512 character inline buffer.
    struct FixedString
    {
        char* pText;                   // 0x000
        unsigned __int64 uiLength;     // 0x008
        char acBuffer[512];            // 0x010

        FixedString() : uiLength(0) { acBuffer[0] = 0; }
    };

    class HttpResponseInfo
    {
    public:
        void* pRequest;                // 0x00
        __int64 iStatusCode;           // 0x08
        FixedString kHeaders;          // 0x10
        FixedString kBody;             // 0x220

        HttpResponseInfo() : pRequest(0), iStatusCode(-1) {}
    };

    class FileChunk;

    class BaseCallback
    {
    public:
        virtual ~BaseCallback() {}
        virtual void Call() = 0;
        virtual UniquePtr<BaseCallback> BaseClone() const = 0;
    };

    template <class T, class I>
    class Callback : public BaseCallback
    {
    public:
        unsigned __int64 uiOperationId;   // 0x08
        bool bHasData;                    // 0x10
        T kData;                          // 0x18
        I kInfo;                          // 0x28

        Callback() : uiOperationId(~0ULL), bHasData(false) {}
        virtual ~Callback() {}
        virtual UniquePtr<Callback> MakePtr() = 0;
        virtual UniquePtr<Callback> Clone() const = 0;
    };

    template <class C, class O>
    class CallbackBind : public C
    {
    public:
        typedef void (O::*Handler)(unsigned __int64, UniquePtr<FileChunk>&&, BNetError, const HttpResponseInfo&);

        O* pOwner;                     // 0x458
        Handler pHandler;              // 0x460

        CallbackBind(O* apOwner, Handler apHandler) : pOwner(apOwner), pHandler(apHandler) {}
        virtual void Call();
        virtual UniquePtr<BaseCallback> BaseClone() const;
        virtual UniquePtr<C> MakePtr();
        virtual UniquePtr<C> Clone() const;
    };

    typedef Callback<UniquePtr<FileChunk>, HttpResponseInfo> FileChunkCallback;
    typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidCallback;
}

// Growing byte buffer that receives the downloaded text.
struct Buffer_1426baf50
{
    void* pAllocator;                  // 0x00
    char* pData;                       // 0x08
    char* pEnd;                        // 0x10
    char* pCapacity;                   // 0x18
    bool bUnknown20;                   // 0x20, meaning unknown

    Buffer_1426baf50() : pAllocator(&DAT_1466a4cf0), pData(0), pEnd(0), pCapacity(0), bUnknown20(false) {}
};

// Download request for one file (the constructor at 0x14261f320).
namespace FUN_14261f320
{
    class C_14261f320
    {
    public:
        char acUnknown000[0x128];          // request state, not used here
        unsigned __int64 uiOperationId;    // 0x128

        C_14261f320(const char* apUrl, char* apBuffer, unsigned int auiLimit, const bnet::BaseCallback& arCallback,
                    void* const& arUnknown, void* apContext);
    };
}

class ContextSource_1426baf50
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void* GetContext();
};

struct Client_1426baf50
{
    void* pUnknown00;                  // meaning unknown
    ContextSource_1426baf50 kSource;   // 0x08
};

extern Client_1426baf50* DAT_1466a3978;

bnet::UniquePtr<Buffer_1426baf50> FUN_1426ba680(Buffer_1426baf50* apBuffer);
void FUN_1426daa50(Buffer_1426baf50* apBuffer, unsigned int auiSize);

namespace bnet
{
    template <class T, unsigned N>
    struct FixedStorage
    {
        T* first;                      // 0x00
        T* last;                       // 0x08
        T* limit;                      // 0x10
        unsigned __int64 length;       // 0x18
        T local[N];                    // 0x20, used until the text grows
    };

    class LegalDocument
    {
    public:
        // src: PDB 1.10.155 ?CreateDownloader@LegalDocument@bnet@@AEAAPEAVFileDownloader@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z // src: PC_PDB_2019 0x1426baf50
        FUN_14261f320::C_14261f320* CreateDownloader(const VoidCallback& arCallback);

    private:
        void FUN_1426bb2c0(unsigned __int64 aOperationId, UniquePtr<FileChunk>&& aspChunk, BNetError aeError,
                           const HttpResponseInfo& arInfo);

        void* pUnknown000;                         // 0x000
        FixedStorage<char, 0xd0> kUrl;             // 0x008
        UniquePtr<Buffer_1426baf50> kContent;      // 0x0f8
        unsigned __int64 uiUnknown108;             // 0x108
        UniquePtr<VoidCallback> kCallback;         // 0x110
        unsigned __int64 uiUnknown120;             // 0x120
    };
}

FUN_14261f320::C_14261f320* bnet::LegalDocument::CreateDownloader(const VoidCallback& arCallback)
{
    kCallback = arCallback.Clone();
    uiUnknown120 = 0;
    kContent = FUN_1426ba680(new (DAT_1465a34b8(sizeof(Buffer_1426baf50))) Buffer_1426baf50());
    FUN_1426daa50(kContent.pObject, 0xc801);

    char* pBuffer = kContent.pObject->pData;
    const char* pUrl = kUrl.limit == kUrl.first ? kUrl.local : kUrl.first;
    FUN_14261f320::C_14261f320* pRequest;
    {
        ContextSource_1426baf50& rSource = DAT_1466a3978->kSource;
        CallbackBind<FileChunkCallback, LegalDocument> kBind(this, &LegalDocument::FUN_1426bb2c0);
        void* pUnknown = 0;
        void* pContext = rSource.GetContext();
        pRequest = new (DAT_1465a34b8(0x408)) FUN_14261f320::C_14261f320(pUrl, pBuffer, 0xc800, kBind, pUnknown, pContext);
    }
    kCallback.pObject->uiOperationId = pRequest->uiOperationId;
    return pRequest;
}
}   // namespace f4m_1426baf50
