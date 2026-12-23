// src/f4staging/f4blk_1402d0000_6_f4_mbsfixedstring-bsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x1402d6f00
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1402d6f00 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS


// The material-swap pattern lambda, written out as the closure class the compiler generates: its three captures and its call operator.

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

class BGSMaterialSwap
{
public:
    struct Entry
    {
        BSFixedString swapPattern;
    };
};

// Q14: the engine's array template (destructor through Clear, subscript through QBuffer); its exact inline bodies decide
// the operand order of the element loads in the matching loop.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::QBuffer())[aiIndex]; }

    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* pItems = static_cast<T*>(Allocator::QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i)
            pItems[i].~T();
    }

    void Clear(bool abFreeMemory)
    {
        if (Allocator::QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));
        if (uiIndex != -1)
        {
            T* element = &(*this)[uiIndex];
            if (element)
                *element = aItem;
        }
        return uiIndex;
    }

    T* AddNew()
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));
        return &(*this)[uiIndex];
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace WildCard
{
    bool Match(const char* text, const char* pattern, unsigned int flags);
}

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
const char* BSstristr(const char* haystack, const char* needle);

class lambda_8b297e853be91dc3c22f6b8186142a5b
{
public:
    const BSFixedString& arcBase;
    BSFixedString& arcSwap;
    bool& bfound;

    BSContainer::ForEachResult operator()(const BSFixedString& arcBasePattern, const BGSMaterialSwap::Entry& arkData) const;
};

// src: PC_PDB_2019 0x1402d6f00
BSContainer::ForEachResult lambda_8b297e853be91dc3c22f6b8186142a5b::operator()(const BSFixedString& arcBasePattern, const BGSMaterialSwap::Entry& arkData) const
{
    const char* pcBaseText = arcBase.QString();

    if (arcBasePattern.QLength() != 0 && WildCard::Match(pcBaseText, arcBasePattern.QString(), 0))
    {
        if (strchr(arkData.swapPattern.QString(), '*') == nullptr)
        {
            arcSwap = arkData.swapPattern;
            bfound = true;
        }
        else
        {
            char cswapText[260];
            char cbasePatternText[260];
            char ctempBuf[260];

            BSScrapArray<const char*> basePatternTokensA;
            BSScrapArray<const char*> swapPatternTokensA;

            char* pnextTok;

            FormatTextBuffer(cbasePatternText, 260, arcBasePattern.QString());

            const char delim[2] = "*";

            bool bTrailingStar = arcBasePattern.QLength() != 0 && cbasePatternText[arcBasePattern.QLength() - 1] == '*';

            if (arcBasePattern.QLength() != 0 && cbasePatternText[0] == '*')
            {
                if (const char** ppToken = basePatternTokensA.AddNew())
                    *ppToken = nullptr;
            }

            char* token = strtok_s(cbasePatternText, delim, &pnextTok);

            while (token != nullptr)
            {
                if (token == nullptr)
                    break;

                size_t tokenLen = strlen(token);
                char* tokenCopy = static_cast<char*>(MemoryManager::Instance().Allocate(tokenLen + 1, 0, false));
                FormatTextBuffer(tokenCopy, tokenLen + 1, token);
                basePatternTokensA.Add(tokenCopy);

                token = strtok_s(nullptr, delim, &pnextTok);
                if (token == nullptr && !bTrailingStar)
                    break;

                if (const char** ppToken = basePatternTokensA.AddNew())
                    *ppToken = nullptr;
            }

            FormatTextBuffer(cswapText, 260, arkData.swapPattern.QString());

            bTrailingStar = arkData.swapPattern.QLength() != 0 && cswapText[arkData.swapPattern.QLength() - 1] == '*';

            if (arcBasePattern.QLength() != 0 && cbasePatternText[0] == '*')
            {
                if (const char** ppToken = swapPatternTokensA.AddNew())
                    *ppToken = nullptr;
            }

            token = strtok_s(cswapText, delim, &pnextTok);

            while (token != nullptr)
            {
                if (token == nullptr)
                    break;

                size_t tokenLen = strlen(token);
                char* tokenCopy = static_cast<char*>(MemoryManager::Instance().Allocate(tokenLen + 1, 0, false));
                FormatTextBuffer(tokenCopy, tokenLen + 1, token);
                swapPatternTokensA.Add(tokenCopy);

                token = strtok_s(nullptr, delim, &pnextTok);
                if (token == nullptr && !bTrailingStar)
                    break;

                if (const char** ppToken = swapPatternTokensA.AddNew())
                    *ppToken = nullptr;
            }

            bool bMismatch = false;
            cswapText[0] = '\0';

            for (uint32_t i = 0; !bMismatch && i < basePatternTokensA.size; ++i)
            {
                const char* baseToken = basePatternTokensA[i];

                if (baseToken != nullptr)
                {
                    if (BSstristr(pcBaseText, baseToken) == pcBaseText)
                    {
                        if (i < swapPatternTokensA.size)
                            strcat_s(cswapText, 260, swapPatternTokensA[i]);

                        pcBaseText += strlen(baseToken);
                    }
                    else
                    {
                        bMismatch = true;
                    }
                }
                else
                {
                    const char* found;

                    if (i < basePatternTokensA.size - 1)
                    {
                        // Q14: the next token read into a named local first (sets the registers of this load)
                        const char* nextToken = basePatternTokensA[i + 1];
                        found = BSstristr(pcBaseText, nextToken);
                        if (found == nullptr)
                            bMismatch = true;
                    }
                    else
                    {
                        found = pcBaseText + strlen(pcBaseText);
                    }

                    if (!bMismatch)
                    {
                        size_t prefixLen = strlen(pcBaseText) - strlen(found);
                        strncpy_s(ctempBuf, prefixLen + 1, pcBaseText, prefixLen);
                        ctempBuf[prefixLen] = '\0';
                        strcat_s(cswapText, 260, ctempBuf);
                        pcBaseText = found;
                    }
                }
            }

            if (!bMismatch)
            {
                if (swapPatternTokensA.size == basePatternTokensA.size + 1)
                    strcat_s(cswapText, 260, swapPatternTokensA[swapPatternTokensA.size - 1]);

                arcSwap << cswapText;
                bfound = true;
            }
        }
    }

    return bfound ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace f4m_1402d6f00
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
