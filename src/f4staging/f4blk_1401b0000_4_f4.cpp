// src/f4staging/f4blk_1401b0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <string.h>

// @f4 0x1401b4330
namespace f4m_1401b4330 {
// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSStringPool
{
public:
    class Entry;
};

class BSFixedStringCS
{
public:
    BSFixedStringCS& operator<<(const char* apString);
    const char* QString() const;
    static const BSFixedStringCS& QEmptyString();
    BSFixedStringCS& operator=(const BSFixedStringCS&);

private:
    BSStringPool::Entry* pData;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t aSize, size_t aAlignment);
        ~AutoScrapBuffer();

        void* pBuffer;
    };
};

namespace
{
    const char* const pTagPrefixC = "<ID=";

    // src: PC_PDB_2019 0x1401b4330
    void UpdateTaggedString(BSFixedStringCS& arDest, const char* apNewText)
    {
        MemoryContextScope kContext(0x61);
        if (!apNewText)
            apNewText = "";

        const char* pOld = arDest.QString();
        const bool bTagged = pOld ? strncmp(pOld, pTagPrefixC, 4) == 0 : false;
        if (bTagged)
        {
            const unsigned int uiTagLength = 13;
            unsigned int uiSize = static_cast<unsigned int>(strlen(apNewText)) + uiTagLength + 1;
            MemoryManager::AutoScrapBuffer buf(uiSize, 8);
            char* pBuffer = static_cast<char*>(buf.pBuffer);
            const char* pTaggedText = arDest.QString();
            strncpy_s(pBuffer, uiTagLength + 1, pTaggedText, uiTagLength);
            strcpy_s(pBuffer + uiTagLength, uiSize - uiTagLength, apNewText);
            arDest << pBuffer;
        }
        else if (!*apNewText)
            arDest = BSFixedStringCS::QEmptyString();
        else
            arDest << apNewText;
    }
}
}   // namespace f4m_1401b4330

// @f4 0x1401b4490
namespace f4m_1401b4490 {
class BSFixedStringCS {
public:
    unsigned int QLength() const;
    const char* QString() const;

    void* pString;
};

namespace MemoryManager {
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* pData;
    };
}

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void** AssignStringHandle(void** handle, const char* string);

int FUN_1401b6d30(const char* text);

// Replaces the "<ID=XXXXXXXX>" prefix of the string with the given form ID (or adds one).
bool FUN_1401b4490(BSFixedStringCS* string, uint32_t formID)
{
    bool result = true;
    unsigned int size = string->QLength() + 14;
    MemoryManager::AutoScrapBuffer buffer(size, 8);
    char* text = (char*)buffer.pData;

    const char* current = string->QString();
    bool hasID = false;
    if (current) {
        hasID = strncmp(current, "<ID=", 4) == 0;
    }
    if (hasID) {
        if (FUN_1401b6d30(string->QString()) == -1) {
            char badString[260] = { 0 };
            strncpy_s(badString, string->QString(), sizeof(badString) - 1);
            result = false;
        } else {
            FormatTextBuffer(text, size, "%s%08X%c%s", "<ID=", formID, '>', string->QString() + 13);
            AssignStringHandle(&string->pString, text);
        }
    } else {
        FormatTextBuffer(text, size, "%s%08X%c%s", "<ID=", formID, '>', string->QString());
        AssignStringHandle(&string->pString, text);
    }
    return result;
}
}   // namespace f4m_1401b4490
