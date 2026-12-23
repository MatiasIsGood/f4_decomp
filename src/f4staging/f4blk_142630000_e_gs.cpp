// src/f4staging/f4blk_142630000_e_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14263eb00
namespace f4m_14263eb00 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14263eb00 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14263eb00() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14263eb00 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14263eb00() : ptr(0), len(0) {}
    ~NetStringBase_14263eb00() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14263eb00 : NetStringBase_14263eb00 {
    wchar_t buf[48];

    NetString48_14263eb00(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_14263eb00() {}
};

NetString2000_14263eb00 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_14263eb00& name, const NetString2000_14263eb00& val);

struct HttpRequest_14263eb00 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14263eb00::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_14263eb00(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_14263eb00

// @f4 0x14263edd0
namespace f4m_14263edd0 {
// FUN_14263edd0: bnet::UgcAddReleaseNoteRequest, virtual function slot 3.

namespace bnet
{
typedef unsigned long long ErrorCode;

inline ErrorCode MakeErrorCode(unsigned int auiCategory, unsigned int auiCode)
{
    return ((unsigned long long)auiCategory << 32) | auiCode;
}

template <class T> class UniquePtr;
class BaseCallback;
template <> class UniquePtr<BaseCallback>
{
public:
    void* pImpl;
    ~UniquePtr();
};
typedef UniquePtr<BaseCallback> Result;

struct JsonValue
{
    int iType;
    unsigned int uiCode;
};

struct ReleaseNote
{
    void* pFirst;
    char data[0x328];
};

void FUN_142622cb0(ReleaseNote* apNote);                                // ~ReleaseNote
ReleaseNote* FUN_14263e880(ReleaseNote* apNote, const ReleaseNote* apOther);  // ReleaseNote::operator=

struct ParseInfo
{
    unsigned long long uiLine;
    unsigned long long uiColumn;
    char szMessage[0x200];
};

struct ReleaseNoteData
{
    char pad0[0x10];
    bool bValid;               // 10
    ReleaseNote kNote;         // 18
    ErrorCode kRequestError;   // 348
};

inline void DestroyElement(ReleaseNote* apElement)
{
    if (apElement)
        FUN_142622cb0(apElement);
}

}  // namespace bnet

extern "C" void (*DAT_1465a34c0)(void*);

namespace bnet
{
template <class T, unsigned int N>
struct InlineVector
{
    InlineVector() : pBegin(0), pEnd(0), uiCapacity(0), uiSize(0) {}
    __forceinline ~InlineVector()
    {
        Clear();
        if (pBegin)
        {
            T* pLast = pEnd;
            for (T* p = pBegin; p != pLast; ++p)
                DestroyElement(p);
            DAT_1465a34c0(pBegin);
        }
    }

    __forceinline void Clear()
    {
        if (pBegin == pEnd)
        {
            T* pStorage = (T*)kStorage;
            for (unsigned long long i = 0; i < uiSize; ++i)
                FUN_142622cb0(&pStorage[i]);
        }
        else
        {
            T* p = pBegin;
            T* pLast = pEnd;
            do
            {
                DestroyElement(p);
                ++p;
            } while (p != pLast);
            pEnd = pBegin;
        }
        uiSize = 0;
    }

    T* Data() { return pBegin != pEnd ? pBegin : (T*)kStorage; }

    T* pBegin;
    T* pEnd;
    unsigned long long uiCapacity;
    unsigned long long uiSize;
    char kStorage[sizeof(T) * N];
};

uint32_t FUN_142682670(JsonValue* apJson);
ErrorCode FUN_142679c70(unsigned int auiCode, uint32_t auiKind);
bool FUN_142682e30(JsonValue* apJson);
void* FUN_142682760(JsonValue* apJson);
int FUN_14269fb10(void* apObject, const char* apKey, void** appValue);
void FUN_1426af680(void* apValue, InlineVector<ReleaseNote, 10>* apNotes, ErrorCode* apError, ParseInfo* apInfo);

struct ReleaseNoteData;
Result FUN_14263e330(ReleaseNoteData* const& apData);

class UgcAddReleaseNoteRequest
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual Result FUN_14263edd0(JsonValue* apJson);
    virtual Result MakeResult(ErrorCode akError);  // 20
    virtual void Unk_05();
    virtual void Log(const char* apMessage);  // 30

    void FUN_14263f380(JsonValue* apJson);

    char pad8[0x22648 - 0x8];
    ReleaseNoteData* pData;  // 22648
};

Result UgcAddReleaseNoteRequest::FUN_14263edd0(JsonValue* apJson)
{
    FUN_14263f380(apJson);
    unsigned int uiCode = apJson->uiCode;
    ErrorCode kRequestError = FUN_142679c70(uiCode, FUN_142682670(apJson));
    if (FUN_142682e30(apJson))
        return MakeResult(kRequestError);

    void* pResponse;
    if (FUN_14269fb10(FUN_142682760(apJson), "platform.response", &pResponse))
    {
        Log("\"platform.response\" not found in Json");
        return MakeResult(MakeErrorCode(0x20000, 5));
    }

    InlineVector<ReleaseNote, 10> kNotes;
    ErrorCode kParseError;
    ParseInfo kInfo;
    kInfo.uiColumn = 0;
    kInfo.szMessage[0] = 0;
    FUN_1426af680(pResponse, &kNotes, &kParseError, &kInfo);
    if (kParseError)
    {
        Log(kInfo.szMessage);
        return MakeResult(kParseError);
    }
    if (kNotes.uiSize != 1)
    {
        Log("Expected only one release note in response");
        return MakeResult(MakeErrorCode(0x20000, 6));
    }

    ReleaseNote* pNote = kNotes.Data();
    ReleaseNoteData* pReleaseData = pData;
    pReleaseData->bValid = true;
    FUN_14263e880(&pReleaseData->kNote, pNote);
    pData->kRequestError = kRequestError;
    return FUN_14263e330(pData);
}
}  // namespace bnet
}   // namespace f4m_14263edd0
