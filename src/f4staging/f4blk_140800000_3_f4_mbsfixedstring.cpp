// src/f4staging/f4blk_140800000_3_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1408037f0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1408037f0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1408037f0

struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
};

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();
    void* pUnknown00;  // meaning unknown
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        T Entries[N];  // guessed name
        Page* pNext;  // guessed name
    };

    struct Iterator {
        Iterator(const T* apEntry, const Page* apPage) : pEntry(apEntry), pPage(apPage) {}
        const T& operator*() const { return *pEntry; }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Iterator& operator++()
        {
            ++pEntry;
            if (pEntry >= pPage->Entries + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pEntry = pPage->Entries;
            }
            return *this;
        }
        const T* pEntry;  // guessed name
        const Page* pPage;  // guessed name
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    Iterator end() const
    {
        const T* pEntry = reinterpret_cast<const T*>(pCurrAddPos);
        if (pCurr && pEntry >= pCurr->Entries + N && pCurr->pNext)
            pEntry = pCurr->pNext->Entries;
        return Iterator(pEntry, 0);
    }
    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

class FixedLengthMemoryManagementPol {
public:
    char Buffer[260];  // guessed name: inline storage written by Set and Join
};

template <class T, unsigned int N, class Pol>
class BSStringT : public Pol {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    bool Set(const T* apString, unsigned __int64 auiLength);
    operator const T*() const { return pString ? pString : ""; }
    size_t QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }
    T* pString;  // meaning unknown
    unsigned short sLen;  // meaning unknown
    unsigned short sMaxLen;  // meaning unknown
};

template <unsigned int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

class BGSAnimationSubGraphDataSingleton {
public:
    bool RetrieveSubGraphData(unsigned int auiRaceID, const SubgraphIdentifier& arIdentifier,
                              BSFixedString& arGraphName,
                              BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arFiles) const;
};

namespace DynamicIdleDataSingleton {
    const char QReplaceSymbol();
    const BSFixedString& QSubgraphString();
}

namespace FilePathUtilities {
    bool Join(const char* apPath, const char* apFile, BSStaticStringT<260>& arResult);
}

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

extern BGSAnimationSubGraphDataSingleton* DAT_1458ced70;  // singleton pointer

namespace AnimationSystemUtils {
    bool IsFileInHkxDB(const char* apFilePath);
    bool GetDynamicAnimationFilenameForSubgraphOnly(const BSFixedString& arFilepathWithSymbolsC, const unsigned int& arRaceIDC, const SubgraphIdentifier& arIdentifierC, BSFixedString& arMatchedFilePath);
}

bool AnimationSystemUtils::GetDynamicAnimationFilenameForSubgraphOnly(
    const BSFixedString& arFilepathWithSymbolsC, const unsigned int& arRaceIDC,
    const SubgraphIdentifier& arIdentifierC, BSFixedString& arMatchedFilePath)
{
    bool bFound = false;
    arMatchedFilePath = BSShaderDataEmptyPath();
    if (arFilepathWithSymbolsC.QLength()) {
        if (arFilepathWithSymbolsC.QLength() > DynamicIdleDataSingleton::QSubgraphString().QLength()
            && arFilepathWithSymbolsC.QString()[0] == DynamicIdleDataSingleton::QReplaceSymbol()) {
            const char* pSubgraph = DynamicIdleDataSingleton::QSubgraphString().QString();
            const char* pPathWithoutSymbol = arFilepathWithSymbolsC.QString() + 1;
            if (_strnicmp(pPathWithoutSymbol, pSubgraph, DynamicIdleDataSingleton::QSubgraphString().QLength()))
                goto useOriginalPath;

            BSFixedString unusedGraphName;
            BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> animationFilePathA;
            if (DAT_1458ced70->RetrieveSubGraphData(arRaceIDC, arIdentifierC, unusedGraphName, animationFilePathA)) {
                const char* pPath = arFilepathWithSymbolsC.QString();
                const char* pFileName = &pPath[DynamicIdleDataSingleton::QSubgraphString().QLength()] + 2;
                for (const BSFixedString& animationPath : animationFilePathA) {
                    if (arMatchedFilePath.QLength())
                        break;
                    const char* pAnimationPath = animationPath.QString();
                    BSStaticStringT<260> testHKXAnimPath;
                    testHKXAnimPath.Set(pAnimationPath, 0);
                    FilePathUtilities::Join(testHKXAnimPath, pFileName, testHKXAnimPath);
                    if (testHKXAnimPath.QLength() && AnimationSystemUtils::IsFileInHkxDB(testHKXAnimPath)) {
                        arMatchedFilePath = testHKXAnimPath;
                        bFound = true;
                    }
                }
            }
        } else {
        useOriginalPath:
            arMatchedFilePath = arFilepathWithSymbolsC;
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace f4m_1408037f0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
