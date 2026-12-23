// src/f4staging/f4blk_140f90000_3_f4_mbsfixedstring-bsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x140f93fb0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f93fb0 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class TESRace : public TESForm {};
class BGSKeyword : public TESForm {};
// The race comes from the actor virtual dispatch before reading the process.
struct ActorMethods {
    void *preceding[145];
    TESRace *(*GetRace)(Actor *);
};
struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
};
struct BGSBehaviorRootData {
    BSFixedString IdleManagerRootToUse;
    BSFixedString BehaviorRootFilename;
    SubgraphIdentifier Identifier;
    bool bFirstPerson;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    BSScrapArray() {}
    explicit BSScrapArray(unsigned count) {
        InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(T));
    }
    T &operator[](unsigned i) { return static_cast<T *>(QBuffer())[i]; }
    __forceinline ~BSScrapArray() {
        T *item = static_cast<T *>(data);
        if (item) {
            if (size) {
                size_t count = size;
                do {
                    item->~T();
                    ++item;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
    }
};

extern const char DAT_142c4bb83[];
class FixedLengthMemoryManagementPol;
template <class Char, int N, class Policy> class BSStringT {
  public:
    Char buffer[N];
    Char *pString;
    unsigned short sLen, sMaxLen;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    __forceinline BSStringT(const Char *text) : pString(0), sLen(0), sMaxLen(0) {
        size_t length = text ? strlen(text) : 0;
        size_t capacity = length + 1;
        if (capacity > sMaxLen) {
            pString = buffer;
            sMaxLen = N;
            if (capacity > sMaxLen)
                capacity = sMaxLen;
        }
        if (capacity <= length)
            length = capacity - 1;
        if (pString && text) {
            if (sMaxLen >= 1) {
                size_t bytes = sMaxLen < length ? sMaxLen : length;
                if (text + length > pString && pString + bytes > text)
                    memmove_s(pString, bytes, text, length);
                else
                    memcpy_s(pString, bytes, text, length);
                pString[length] = 0;
                sLen = static_cast<unsigned short>(length <= 65535 ? length : 65535);
            } else
                sLen = 0;
        }
    }
    ~BSStringT() { pString = 0; }
    const char *c_str() const { return pString ? pString : DAT_142c4bb83; }
    unsigned Length() const { return sLen == 65535 ? static_cast<unsigned>(strlen(pString)) : sLen; }
    bool Set(const Char *apString, size_t auiMaxLen = 0);
    BSStringT &operator+=(const Char *apString);
};
template <int N> class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {
    typedef BSStringT<char, N, FixedLengthMemoryManagementPol> Base;

  public:
    BSStaticStringT() {}
    __forceinline explicit BSStaticStringT(const char *text) : Base(text) {}
};
typedef BSStaticStringT<260> Path;
typedef BSScrapArray<BSFixedString> PathArray;
class BGSAnimationSubGraphDataSingleton {
  public:
    bool RetrieveSubGraphData(unsigned auiRaceFormID, const SubgraphIdentifier &arIdentifier,
                              BSFixedString &arGraphName, PathArray &arAnimationPathA) const;
};
extern BGSAnimationSubGraphDataSingleton *DAT_1458ced70;

// The process is the receiver of GetSubGraphRootData.
extern bool FUN_140e71aa0(const AIProcess *, bool, BSScrapArray<BGSBehaviorRootData> &, bool);
namespace {
void StripPrefix(Path &, const BSFixedString &);
}

namespace FilePathUtilities {
bool NormPath(const char *, Path &, bool);
bool SplitPath(const char *, Path &, Path &);
} // namespace FilePathUtilities
namespace AnimationSystemUtils {
bool IsFileInHkxDB(const char *);
}
namespace DynamicIdleDataSingleton {
bool GetWildcardFilePath(const BSFixedString &, PathArray &, const Path &, size_t);
bool GetRandomFileName(TESObjectREFR &, PathArray &, Path &);
bool GetFilePath(const char *, TESObjectREFR &, Path &);
const char QReplaceSymbol();
const char QWildcardSymbol();
const BSFixedString &QSubgraphString();
const BSFixedString &QArchetypeString();
const BSFixedString &QDefaultArchetype();
const BSFixedString &QArchetypePrefix();
const BSFixedString &QFlavorString();
const BSFixedString &GetDefaultFlavor(const char *apSymbolReplace);
const BSFixedString &QFlavorPrefix();
} // namespace DynamicIdleDataSingleton

static inline int ComparePrefix(const char *path, size_t length, const char *token) {
    return _strnicmp(path, token, length);
}
namespace {
// src: PC_PDB_2019 0x140f93fb0
bool GetDynamicIdleFullFilePath(const BSFixedString &arsDirectory, Actor &arActor, Path &arOutPath,
                                const BGSKeyword *apArchetype, const BGSKeyword *apFlavor,
                                bool abAllowActiveButReleasedRoots, PathArray &arAnimationPathA,
                                int aiPathIndex, bool abAltAnimSearch, PathArray *apRandomAnimA,
                                bool abFirstC) {
    using namespace DynamicIdleDataSingleton;
    bool found = false;
    if (arsDirectory.QLength()) {
        const char *directory = arsDirectory.QString();
        const char *endDir = directory + arsDirectory.QLength();
        const char *symbol = strchr(directory, QReplaceSymbol());
        Path sparseDirectory;
        bool usedArchetype = false;
        bool morePaths = false;
        while (symbol && directory < endDir) {
            char pbuffer[260] = {0};
            strncpy_s(pbuffer, symbol - directory + 1, directory, symbol - directory);
            Path preString(pbuffer);
            sparseDirectory += preString.c_str();
            Path skeyword;
            size_t skip = 0;
            // Only a recognized token consumes the replacement marker.
            if (!ComparePrefix(symbol + 1, QSubgraphString().QLength(), QSubgraphString().QString())) {
                skip = QSubgraphString().QLength();
                ++symbol;
                if (aiPathIndex == -1) {
                    TESRace *race = (*reinterpret_cast<ActorMethods **>(&arActor))->GetRace(&arActor);
                    AIProcess *process = arActor.pCurrentProcess;
                    BSScrapArray<BGSBehaviorRootData> activeBehaviorRootA;
                    FUN_140e71aa0(process, true, activeBehaviorRootA, abAllowActiveButReleasedRoots);
                    BSFixedString fullGraphName;
                    unsigned index = -1;
                    BGSBehaviorRootData *root = static_cast<BGSBehaviorRootData *>(activeBehaviorRootA.data);
                    for (unsigned i = 0; i < activeBehaviorRootA.size && index == -1; ++i, ++root)
                        if (root->bFirstPerson == abFirstC)
                            index = i;
                    if (index < activeBehaviorRootA.size)
                        DAT_1458ced70->RetrieveSubGraphData(race->iFormID,
                                                            activeBehaviorRootA[index].Identifier,
                                                            fullGraphName, arAnimationPathA);
                    aiPathIndex = 0;
                }
                if (aiPathIndex >= 0 && static_cast<unsigned>(aiPathIndex) < arAnimationPathA.size)
                    skeyword.Set(arAnimationPathA[aiPathIndex].QString());
                if (++aiPathIndex < static_cast<int>(arAnimationPathA.size))
                    morePaths = true;
                found = true;
            } else if (!ComparePrefix(symbol + 1, QArchetypeString().QLength(), QArchetypeString().QString())) {
                skip = QArchetypeString().QLength();
                ++symbol;
                if (apArchetype) {
                    skeyword.Set(apArchetype->GetFormEditorID());
                    usedArchetype = true;
                } else {
                    skeyword.Set(QDefaultArchetype().QString());
                }
                StripPrefix(skeyword, QArchetypePrefix());
                found = true;
            } else if (!ComparePrefix(symbol + 1, QFlavorString().QLength(), QFlavorString().QString())) {
                skip = QFlavorString().QLength();
                ++symbol;
                skeyword.Set(apFlavor ? apFlavor->GetFormEditorID() : GetDefaultFlavor(symbol).QString());
                StripPrefix(skeyword, QFlavorPrefix());
                found = true;
            }
            sparseDirectory += skeyword.c_str();
            directory = symbol + skip;
            symbol = strchr(directory, QReplaceSymbol());
        }
        if (directory < endDir) {
            Path tail;
            tail.Set(directory, endDir - directory);
            sparseDirectory += tail.c_str();
        }
        Path normalizedPath;
        FilePathUtilities::NormPath(sparseDirectory.c_str(), normalizedPath, true);
        const char *wildcard = strchr(normalizedPath.c_str(), QWildcardSymbol());
        if (wildcard) {
            found = false;
            Path sdir, swildCard;
            PathArray randomAnimA(6);
            if (FilePathUtilities::SplitPath(normalizedPath.c_str(), sdir, swildCard)) {
                sdir += "\\";
                BSFixedString fsdir(sdir.c_str());
                if (abAltAnimSearch) {
                    if (apRandomAnimA)
                        GetWildcardFilePath(fsdir, *apRandomAnimA, swildCard,
                                            wildcard - normalizedPath.c_str() - sdir.Length());
                } else if (GetWildcardFilePath(fsdir, randomAnimA, swildCard,
                                               wildcard - normalizedPath.c_str() - sdir.Length()) &&
                           morePaths) {
                    sdir += "alt_";
                    sdir += swildCard.c_str();
                    BSFixedString saltWildcard(sdir.c_str());
                    GetDynamicIdleFullFilePath(saltWildcard, arActor, arOutPath, apArchetype, apFlavor,
                                               abAllowActiveButReleasedRoots, arAnimationPathA, 0, true,
                                               &randomAnimA, abFirstC);
                }
                found = GetRandomFileName(arActor, randomAnimA, arOutPath);
            }
        } else if (!strrchr(normalizedPath.c_str(), '.')) {
            found = GetFilePath(normalizedPath.c_str(), arActor, arOutPath);
        } else if (found) {
            if (morePaths && !AnimationSystemUtils::IsFileInHkxDB(normalizedPath.c_str()))
                found = false;
            else
                arOutPath.Set(normalizedPath.c_str());
        } else
            usedArchetype = false;
        if (!found) {
            if (morePaths)
                found = GetDynamicIdleFullFilePath(arsDirectory, arActor, arOutPath, apArchetype, apFlavor,
                                                   abAllowActiveButReleasedRoots, arAnimationPathA, aiPathIndex,
                                                   abAltAnimSearch, apRandomAnimA, abFirstC);
            // The fallback writes the output, but its result does not replace the previous status.
            if (!found && usedArchetype)
                GetDynamicIdleFullFilePath(arsDirectory, arActor, arOutPath, 0, apFlavor,
                                           abAllowActiveButReleasedRoots, arAnimationPathA, aiPathIndex,
                                           abAltAnimSearch, apRandomAnimA, abFirstC);
        }
    }
    return found;
}
} // namespace
}   // namespace f4m_140f93fb0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
