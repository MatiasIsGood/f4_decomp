// src/f4staging/f4blk_142620000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142627830
namespace f4m_142627830 {
// src: reasoned name (pushes a named text entry onto a writer's element stack)
typedef void (*FreeFunc)(void*);
extern FreeFunc DAT_1465a34c0;

struct TextBuffer
{
    char* pBegin;
    char* pCur;
    char* pEnd;
    unsigned __int64 uiCount;
    unsigned short usFlags;

    TextBuffer() : pBegin(0), pEnd(0), uiCount(0), usFlags(0) { pCur = 0; }
    ~TextBuffer() throw() { if (pBegin) DAT_1465a34c0(pBegin); }
    void Clear() { uiCount = 0; usFlags = 0; pCur = pBegin; }
    char pad[0x80 - 0x22];
};

struct Element
{
    TextBuffer kName;
    TextBuffer kValue;
    char kStorage[0x2040 - 0x100];
};

struct ElementStack
{
    Element* pCur;
    Element* pBegin;
    Element* pEnd;
    unsigned __int64 uiIndex;
    Element kInline;

    Element* Top() { if (pCur != pBegin) return pCur - 1 + uiIndex; return &kInline - 1 + uiIndex; }
};

struct StringRef { const char* pString; };

void FUN_1426104d0(ElementStack* pStack, Element* pElement);
void FUN_14260cf40(TextBuffer* pBuffer, const char* pText);
unsigned __int64 FUN_14259b740(const char* pText);
void FUN_1426287e0(TextBuffer* pBuffer, const char* pText, unsigned __int64 uiLength);

struct ElementWriter
{
    char pad[0x1198];
    ElementStack kStack;

    void FUN_1426bb4b0(const char* pName, const StringRef& kValue);
};

void ElementWriter::FUN_1426bb4b0(const char* pName, const StringRef& kValue)
{
    {
        Element kElement;
        FUN_1426104d0(&kStack, &kElement);
    }
    Element* pTop = kStack.Top();
    pTop->kName.Clear();
    FUN_14260cf40(&pTop->kName, pName);
    pTop = kStack.Top();
    const char* pText = kValue.pString;
    FUN_1426287e0(&pTop->kValue, pText, FUN_14259b740(pText) + 1);
}
}   // namespace f4m_142627830

// @f4 0x142627990
namespace f4m_142627990 {
// src: reasoned name (pushes a named text entry onto a writer's element stack)
typedef void (*FreeFunc)(void*);
extern FreeFunc DAT_1465a34c0;

struct TextBuffer
{
    char* pBegin;
    char* pCur;
    char* pEnd;
    unsigned __int64 uiCount;
    unsigned short usFlags;

    TextBuffer() : pBegin(0), pEnd(0), uiCount(0), usFlags(0) { pCur = 0; }
    ~TextBuffer() throw() { if (pBegin) DAT_1465a34c0(pBegin); }
    void Clear() { uiCount = 0; usFlags = 0; pCur = pBegin; }
    char pad[0x80 - 0x22];
};

struct Element
{
    TextBuffer kName;
    TextBuffer kValue;
    char kStorage[0x2040 - 0x100];
};

struct ElementStack
{
    Element* pCur;
    Element* pBegin;
    Element* pEnd;
    unsigned __int64 uiIndex;
    Element kInline;

    Element* Top() { if (pCur != pBegin) return pCur - 1 + uiIndex; return &kInline - 1 + uiIndex; }
};

struct StringRef { const char* pString; };

void FUN_1426104d0(ElementStack* pStack, Element* pElement);
void FUN_14260cf40(TextBuffer* pBuffer, const char* pText);
unsigned __int64 FUN_14259b740(const char* pText);
void FUN_1426287e0(TextBuffer* pBuffer, const char* pText, unsigned __int64 uiLength);

struct ElementWriter
{
    char pad[0x1198];
    ElementStack kStack;

    void FUN_142627990(const char* pName, const StringRef& kValue);
};

void ElementWriter::FUN_142627990(const char* pName, const StringRef& kValue)
{
    {
        Element kElement;
        FUN_1426104d0(&kStack, &kElement);
    }
    Element* pTop = kStack.Top();
    pTop->kName.Clear();
    FUN_14260cf40(&pTop->kName, pName);
    pTop = kStack.Top();
    const char* pText = kValue.pString;
    FUN_1426287e0(&pTop->kValue, pText, FUN_14259b740(pText) + 1);
}
}   // namespace f4m_142627990
