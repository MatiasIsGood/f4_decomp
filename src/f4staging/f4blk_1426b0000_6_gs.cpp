// src/f4staging/f4blk_1426b0000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <winhttp.h>

// @f4 0x1426b6fa0
namespace f4m_1426b6fa0 {
namespace bnet {
enum LoggerSeverity {};    // enumerator names unknown
class BdkMemoryLogT;
class Logger {
public:
    template <class T> static void Log(LoggerSeverity eSeverity, const char* pFormat, ...);
};
}

extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const wchar_t* DAT_1438bbd90;
extern void (*DAT_1465a34c0)(void* pMemory);

uint64_t FUN_14259b760(const wchar_t* pText);

// Wide bnet FixedString with N characters of inline storage; the heap vector is used once it has content.
struct VectorW {
    wchar_t* pFirst;
    wchar_t* pLast;
    wchar_t* pEnd;

    VectorW() : pFirst(0), pLast(0), pEnd(0) {}
    ~VectorW() { if (pFirst) DAT_1465a34c0(pFirst); }
    uint64_t capacity() const { return pEnd - pFirst; }
};

template <uint32_t N>
struct FixedStringW {
    VectorW kVector;
    uint64_t uiSize;
    wchar_t aStorage[N];        // real inline buffer (Append caps at N - 1)

    FixedStringW() : uiSize(0) { aStorage[0] = 0; kVector.pLast = kVector.pFirst; }
    const wchar_t* c_str() const { return kVector.capacity() > 0 ? kVector.pFirst : aStorage; }
    uint64_t size() const { return uiSize; }
};

void FUN_14267ef10(FixedStringW<2000>* pString, const wchar_t* pText, uint64_t uiLength);

// Byte buffer: inline storage while the vector is empty (same shape as the FixedString above).
template <uint32_t N>
struct ByteBuffer_1426b6fa0 {
    uint8_t* pFirst;
    uint8_t* pLast;
    uint8_t* pEnd;
    uint64_t uiSize;
    uint8_t aStorage[N];        // real inline buffer
};

// Fields of bnet::WinHttpTransport (layout from its constructor 0x1426b69f0); only what this function needs is named.
struct WinHttpTransport_1426b6fa0 {
    uint64_t uiUnknown00;       // Job vtable
    uint64_t uiUnknown08;       // meaning unknown
    uint64_t uiUnknown10;       // meaning unknown
    uint64_t uiUnknown18;       // Observable vtable
    uint64_t uiUnknown20;       // meaning unknown
    uint64_t uiUnknown28;       // meaning unknown
    uint64_t uiUnknown30;       // meaning unknown
    uint64_t uiUnknown38;       // meaning unknown
    uint64_t uiUnknown40;       // meaning unknown
    uint64_t uiUnknown48;       // meaning unknown
    uint64_t uiUnknown50;       // meaning unknown
    uint64_t uiUnknown58;       // meaning unknown
    uint64_t uiUnknown60;       // meaning unknown
    uint64_t uiUnknown68;       // meaning unknown
    uint64_t uiUnknown70;       // meaning unknown
    HINTERNET hRequest;                     // +0x78
    uint64_t uiUnknown80;                   // meaning unknown
    uint64_t uiUnknown88;                   // meaning unknown
    uint32_t uiError;                       // +0x90
    uint32_t uiUnknown94;                   // meaning unknown
    ByteBuffer_1426b6fa0<0xFA0> kHeaders;   // +0x98
    ByteBuffer_1426b6fa0<0x1FA0> kBody;     // +0x1058 (guessed name)
    uint64_t uiUnknown3018;                 // meaning unknown
    int64_t iHeaderBytes;                   // +0x3020, starts at 0xa2 (guessed name)
    int32_t iUnknown3028;                   // meaning unknown
};

// A request header as name and value text (guessed; the inline sizes are guesses too).
struct HttpHeader_1426b6fa0 {
    FixedStringW<48> kName;
    FixedStringW<48> kValue;
};

// src: reasoned: builds "name<separator>value" and hands it to WinHttpAddRequestHeaders
bool WinHttpTransport_AddHeader(WinHttpTransport_1426b6fa0* pTransport, const HttpHeader_1426b6fa0* pHeader)
{
    FixedStringW<2000> kLine;
    FUN_14267ef10(&kLine, pHeader->kName.c_str(), pHeader->kName.size());
    const wchar_t* pSeparator = DAT_1438bbd90;
    if (!pSeparator) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
            bnet::Logger::Log<bnet::BdkMemoryLogT>((bnet::LoggerSeverity)4, DAT_1430383c0, "Appending FixedString with nullptr");
    } else {
        FUN_14267ef10(&kLine, pSeparator, FUN_14259b760(pSeparator));
    }
    FUN_14267ef10(&kLine, pHeader->kValue.c_str(), pHeader->kValue.size());
    int iLength = (int)kLine.size();
    pTransport->iHeaderBytes += iLength + 2;
    return WinHttpAddRequestHeaders(pTransport->hRequest, kLine.c_str(), iLength, WINHTTP_ADDREQ_FLAG_ADD_IF_NEW) != 0;
}
}   // namespace f4m_1426b6fa0
