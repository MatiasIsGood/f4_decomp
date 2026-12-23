// src/f4staging/f4blk_142720000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x142723bb0
namespace f4m_142723bb0 {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

// The vtables of BSScript::Internal::CachedErrorMessageImpl<lambda> for the two messages of this function.  src: RTTI
// The closure types' names hash the original source path, so the vtables are stored by address.
extern const void* DAT_14307d4b8[];
extern const void* DAT_14307d4d0[];

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* QString() const;

    const char* data;
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t auiOffset, int aiOrigin) const;
    virtual int Read(uint64_t auiNumBytes, char* apBytes) const;
    virtual int Write(uint64_t auiNumBytes, const char* apBytes);
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    T* pObject;
};

// ICachedErrorMessage's constructor and destructor (0x14270a120, 0x14270a140).
void FUN_14270a120(void* apMessage);
void FUN_14270a140(void* apMessage);

namespace BSScript
{
class CompiledScriptLoader;

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };

    template <class T>
    void PostCachedError(const void* const* apVtable, const T& arFunctor, const char* apFileName, Severity aeSeverity);

private:
    void PostCachedError(const ICachedErrorMessage& arMessage, const char* apFileName, Severity aeSeverity);
};

class IStore : public BSStorage
{
public:
    virtual bool Open(const char* apFileName) = 0;
    virtual void Close() = 0;
    virtual const BSFixedString& GetRelPath() = 0;
};

namespace Internal
{
class ReadableStringTable
{
public:
    void* pStringTable;
    void* pEntries;
    uint64_t uiCount;
};

// ICachedErrorMessage as seen by the impl classes: constructed and destroyed by the real functions, then given the
// impl's vtable.
struct CachedErrorMessageBase
{
    CachedErrorMessageBase(const void* const* apVtable)
    {
        FUN_14270a120(this);
        vtable = apVtable;
    }
    ~CachedErrorMessageBase() { FUN_14270a140(this); }

    operator const ICachedErrorMessage&() const { return *reinterpret_cast<const ICachedErrorMessage*>(this); }

    const void* const* vtable;
};

// CachedErrorMessageImpl<T>: keeps a reference to the functor that formats the message, and the message once built.
template <class T>
struct CachedErrorMessageImpl : public CachedErrorMessageBase
{
    CachedErrorMessageImpl(const void* const* apVtable, const T& arFunctor)
        : CachedErrorMessageBase(apVtable), rFunctor(arFunctor)
    {
    }

    const T& rFunctor;
    BSFixedString kCachedMessage;
};

// The closure of the message lambdas: the function name, captured by reference.
struct NameCapture
{
    NameCapture(const BSFixedString& arName) : rName(arName) {}

    const BSFixedString& rName;
};
}

template <class T>
inline void ErrorLogger::PostCachedError(const void* const* apVtable, const T& arFunctor, const char* apFileName,
                                         Severity aeSeverity)
{
    PostCachedError(Internal::CachedErrorMessageImpl<T>(apVtable, arFunctor), apFileName, aeSeverity);
}

namespace UnlinkedTypes
{
class Function
{
public:
    Function();
    ~Function();

    static void* operator new(size_t stSize)
    {
        ScrapHeap* pHeap = MemoryManager::GetSingleton().GetThreadScrapHeap();
        ScrapHeap** ppBlock = static_cast<ScrapHeap**>(pHeap->Allocate(stSize + sizeof(ScrapHeap*), 8));
        if (ppBlock)
        {
            *ppBlock = pHeap;
            ++ppBlock;
        }
        return ppBlock;
    }

    bool ReadFromStorage(const Internal::ReadableStringTable& arStringTable, const BSStorage& arStorage,
                         uint8_t aucMajorVersion, uint8_t aucMinorVersion, bool abDebugInfo, const char* apFileName,
                         ErrorLogger& arErrorLogger);
    void Swap(Function& arOther);

    char pad00[0x10];
    bool bIsNative;
    char pad11[0x78 - 0x11];
    uint32_t uiInstructionCount;
    char pad7c[0xa8 - 0x7c];
    uint32_t uiLocalCount;
    char padac[0xe8 - 0xac];
};
}

class ILoader
{
public:
    virtual ~ILoader();
};

class CompiledScriptLoader : public ILoader
{
protected:
    bool ReadFunctionData(const BSFixedString& asName, UnlinkedTypes::Function*& arpResult);

    ErrorLogger& rErrorHandler;
    BSTSmartPointer<IStore> pScriptStore;
    Internal::ReadableStringTable StringTable;
    uint8_t ucFileMajorVersion;
    uint8_t ucFileMinorVersion;
    uint8_t ucLoadFlags;
};

// Reads one function's data from the store into a new scrap-heap Function; native functions that carry code or
// locals are reported as errors.
// src: PC_PDB_2019 0x142723bb0
bool CompiledScriptLoader::ReadFunctionData(const BSFixedString& asName, UnlinkedTypes::Function*& arpResult)
{
    UnlinkedTypes::Function kfunction;
    const char* pFileName = pScriptStore->GetRelPath().QString();
    // Debug information is read only when both load flags are set; the int-valued select keeps the two bit tests as
    // branches (a plain && or a bool ternary is lowered differently).
    bool bResult = kfunction.ReadFromStorage(StringTable, *pScriptStore, ucFileMajorVersion, ucFileMinorVersion,
                                             ((ucLoadFlags & 1) && (ucLoadFlags & 2)) ? 1 : 0, pFileName, rErrorHandler);
    if (bResult)
    {
        if (kfunction.bIsNative)
        {
            if (kfunction.uiInstructionCount > 0)
            {
                // The file name is fetched before the message object (and its closure) is built.
                const char* pErrorFileName = pScriptStore->GetRelPath().QString();
                rErrorHandler.PostCachedError(DAT_14307d4b8, Internal::NameCapture(asName), pErrorFileName,
                                              ErrorLogger::kError);
            }
            if (kfunction.uiLocalCount > 0)
            {
                const char* pErrorFileName = pScriptStore->GetRelPath().QString();
                rErrorHandler.PostCachedError(DAT_14307d4d0, Internal::NameCapture(asName), pErrorFileName,
                                              ErrorLogger::kError);
            }
        }
        arpResult = new UnlinkedTypes::Function;
        arpResult->Swap(kfunction);
    }
    else
    {
        arpResult = 0;
    }
    return bResult;
}
}
}   // namespace f4m_142723bb0

// @f4 0x142723e00
namespace f4m_142723e00 {
// src: PC_PDB_2019 0x142723e00 BSScript::CompiledScriptLoader::VerifyFunctionSignatures (BSScript/BSScriptCompiledScriptLoader.cpp)

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& aRHS);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aRHS);
    const char* QString() const;
    bool operator==(const BSFixedString& aRHS) const { return pData == aRHS.pData; }
    const char* pData;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiStart);
}

extern BSFixedString DAT_14671e948;
extern const void* const DAT_14307d4e8;

template <class K, class V>
struct BSTScatterTableKV {
    BSTScatterTableKV(const K& aKey, const V& aValue) : key(aKey), value(aValue) {}
    K key;
    V value;
};

struct BSTScatterTableDefaultKVStorage {};
template <class K, class V, class Storage = BSTScatterTableDefaultKVStorage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> class BSTScatterTableScrapAllocator {};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase;

template <class K, class V>
class BSTScatterTableBase<
    BSTScatterTableTraits<
        K, V,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >,
        8> >
{
public:
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableKV<K, V> KV;

    struct const_iterator {
        const_iterator() : pCurr(0), pEnd(0) {}
        const_iterator(Entry* apCurr, Entry* apEnd) : pCurr(apCurr), pEnd(apEnd) {}

        bool operator!=(const const_iterator& aRHS) const { return pCurr != aRHS.pCurr; }

        void operator++()
        {
            do {
                ++pCurr;
            } while (pCurr < pEnd && !pCurr->pNext);
        }

        void SkipEmpty()
        {
            for (bool b = true; b; ) {
                if (pCurr < pEnd && !pCurr->pNext)
                    ++pCurr;
                else
                    b = false;
            }
        }
        Entry* pCurr;
        Entry* pEnd;
    };

    static __forceinline unsigned int HashKey(const K& aKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return uiCRC;
    }

    __forceinline const_iterator begin() const
    {
        const_iterator it;
        if (pEntries) {
            it.pCurr = pEntries;
            it.pEnd = pEntries + uiSize;
            const_iterator& rit = it;
            rit.SkipEmpty();
        }
        return it;
    }

    __forceinline const_iterator end() const
    {
        Entry* pEnd = pEntries ? pEntries + uiSize : 0;
        return const_iterator(pEnd, pEnd);
    }

    __forceinline Entry* FindEntry(const K& aKey) const
    {
        unsigned int uiHash = HashKey(aKey);
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = pEntries + (uiHash & (uiSize - 1));
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == aKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(const K& aKey, V& arOut) const
    {
        Entry* pEntry = FindEntry(aKey);
        bool bFound = (pEntry != 0);
        if (bFound)
            arOut = pEntry->value;
        return bFound;
    }

    __forceinline void SetAt(const K& aKey, const V& aValue)
    {
        unsigned int uiHash = HashKey(aKey);
        for (;;) {
            if (pEntries) {
                Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
                unsigned int uiMask = uiSize - 1;
                if (!pEntry->pNext) {
                    new (pEntry) KV(aKey, aValue);
                    --uiFreeCount;
                    pEntry->pNext = pSentinel;
                    return;
                }
                Entry* pCurr = pEntry;
                for (;;) {
                    if (pCurr->key == aKey) {
                        pCurr->value = aValue;
                        return;
                    }
                    pCurr = pCurr->pNext;
                    if (pCurr == pSentinel)
                        break;
                }
                Entry* pFree = 0;
                if (uiFreeCount) {
                    unsigned int uiIdx = uiLastFreeIndex;
                    do {
                        uiIdx = (uiIdx - 1) & uiMask;
                        Entry* pCand = pEntries + uiIdx;
                        if (!pCand->pNext)
                            pFree = pCand;
                    } while (!pFree);
                    uiLastFreeIndex = uiIdx;
                    --uiFreeCount;

                    unsigned int uiHomeHash = HashKey(pEntry->key);
                    Entry* pHome = pEntries + (uiHomeHash & (uiSize - 1));
                    if (pEntry == pHome) {
                        Entry* pOldNext = pEntry->pNext;
                        new (pFree) KV(aKey, aValue);
                        pFree->pNext = pOldNext;
                        pEntry->pNext = pFree;
                    } else {
                        Entry* pPrev = pHome;
                        while (pPrev->pNext != pEntry)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                        pPrev->pNext = pFree;
                        new (pEntry) KV(aKey, aValue);
                        pEntry->pNext = pSentinel;
                    }
                    return;
                }
            }
            Rehash();
        }
    }

    __forceinline void Insert(const K& aKey, const V& aValue)
    {
        unsigned int uiHash = HashKey(aKey);
        for (;;) {
            if (pEntries) {
                unsigned int uiMask = uiSize - 1;
                Entry* pEntry = pEntries + (uiHash & uiMask);
                if (!pEntry->pNext) {
                    new (pEntry) KV(aKey, aValue);
                    --uiFreeCount;
                    pEntry->pNext = pSentinel;
                    return;
                }
                Entry* pCurr = pEntry;
                for (;;) {
                    if (pCurr->key == aKey) {
                        pCurr->value = aValue;
                        return;
                    }
                    pCurr = pCurr->pNext;
                    if (pCurr == pSentinel)
                        break;
                }
                Entry* pFree = 0;
                if (uiFreeCount) {
                    unsigned int uiIdx = uiLastFreeIndex;
                    do {
                        uiIdx = (uiIdx - 1) & uiMask;
                        Entry* pCand = pEntries + uiIdx;
                        if (!pCand->pNext)
                            pFree = pCand;
                    } while (!pFree);
                    uiLastFreeIndex = uiIdx;
                    --uiFreeCount;

                    unsigned int uiHomeHash = HashKey(pEntry->key);
                    Entry* pHome = pEntries + (uiHomeHash & (uiSize - 1));
                    if (pEntry == pHome) {
                        Entry* pOldNext = pEntry->pNext;
                        new (pFree) KV(aKey, aValue);
                        pFree->pNext = pOldNext;
                        pEntry->pNext = pFree;
                    } else {
                        Entry* pPrev = pHome;
                        while (pPrev->pNext != pEntry)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                        pPrev->pNext = pFree;
                        new (pEntry) KV(aKey, aValue);
                        pEntry->pNext = pSentinel;
                    }
                    return;
                }
            }
            Rehash();
        }
    }

protected:
    __declspec(noalias) BSTScatterTableBase(unsigned int auiSize);
    __declspec(noalias) ~BSTScatterTableBase();

private:
    void Rehash();

public:
    unsigned int uiPad00;
    unsigned int uiSize;
    unsigned int uiFreeCount;
    unsigned int uiLastFreeIndex;
    Entry* pSentinel;
    void* pScrapHeap;
    Entry* pEntries;
};

template <class K, class V>
void BSTScatterTableBase<
    BSTScatterTableTraits<
        K, V,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >,
        8> >::Rehash()
{
    unsigned int uiNewSize = uiSize ? (uiSize * 2) : 8;
    Entry* pOld = pEntries;
    unsigned int uiOldSize = uiSize;
    Entry* pNew = static_cast<Entry*>(MemoryManager::Instance().Allocate(uiNewSize * sizeof(Entry), 0, false));
    if (!pNew)
        return;
    for (unsigned int i = 0; i < uiNewSize; ++i)
        pNew[i].pNext = 0;
    pEntries = pNew;
    uiSize = uiNewSize;
    uiFreeCount = uiNewSize;
    uiLastFreeIndex = uiNewSize;
    if (pOld) {
        for (unsigned int i = 0; i < uiOldSize; ++i) {
            if (pOld[i].pNext) {
                unsigned int h = HashKey(pOld[i].key);
                unsigned int idx = h & (uiNewSize - 1);
                Entry* dst = pNew + idx;
                if (!dst->pNext) {
                    memcpy_s(dst, sizeof(Entry), &pOld[i], sizeof(Entry));
                    dst->pNext = pSentinel;
                    --uiFreeCount;
                } else {
                    unsigned int freeIdx = uiLastFreeIndex;
                    Entry* pFree = 0;
                    do {
                        freeIdx = (freeIdx - 1) & (uiNewSize - 1);
                        if (!pNew[freeIdx].pNext)
                            pFree = &pNew[freeIdx];
                    } while (!pFree);
                    uiLastFreeIndex = freeIdx;
                    memcpy_s(pFree, sizeof(Entry), &pOld[i], sizeof(Entry));
                    pFree->pNext = dst->pNext;
                    dst->pNext = pFree;
                    --uiFreeCount;
                }
            }
        }
        MemoryManager::Instance().Deallocate(pOld, false);
    }
}

template <class K, class V>
class BSTScrapHashMap
{
public:
    typedef BSTScatterTableBase<
        BSTScatterTableTraits<
            K, V,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<K>,
            BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >,
            8> > Base;

    class Inner : public Base {
    public:
        Inner(unsigned int auiSize) : Base(auiSize) {}
    };

    BSTScrapHashMap(unsigned int auiSize) : kTable(auiSize) {}

    uint64_t uiPadHeader;
    Inner kTable;
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMsg) const = 0;
};

namespace Internal {
struct VerifySigLambda {
    VerifySigLambda(const BSFixedString& s1, const BSFixedString& s2, const BSFixedString& s3)
        : pStateName(&s1), pOtherState(&s2), pFuncName(&s3) {}
    const BSFixedString* pStateName;
    const BSFixedString* pOtherState;
    const BSFixedString* pFuncName;
};

class __declspec(novtable) LambdaErrorHead : public ICachedErrorMessage {
public:
    LambdaErrorHead(const void* const* apVtable, const VerifySigLambda& arLambda)
        : pLambda(&arLambda)
    {
        *reinterpret_cast<const void* const**>(this) = apVtable;
    }
    const VerifySigLambda* pLambda;
};

class __declspec(novtable) LambdaErrorMessage : public LambdaErrorHead {
public:
    LambdaErrorMessage(const void* const* apVtable, const VerifySigLambda& arLambda)
        : LambdaErrorHead(apVtable, arLambda)
    {}
    virtual void GetErrorMsg(BSFixedString& arMsg) const;
    BSFixedString sCachedValue;
};
}

class CompiledScriptLoader;

class ErrorLogger {
public:
    enum Severity { ERR_INFO, ERR_WARNING, ERR_ERROR, ERR_FATAL };
    __forceinline void PostError(const Internal::VerifySigLambda& arLambda, const char* apFile, Severity aeSeverity)
    {
        Internal::LambdaErrorMessage msg(&DAT_14307d4e8, arLambda);
        PostCachedError(msg, apFile, aeSeverity);
    }
private:
    friend class CompiledScriptLoader;
    void PostCachedError(const ICachedErrorMessage& arMessage, const char* apFile, Severity aeSeverity);
};

class IStore {
public:
    virtual ~IStore();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual const BSFixedString& GetSourceName(); // +0x40
};

namespace UnlinkedTypes {
class Function {
public:
    bool SignatureMatches(const Function& aOther) const;
};

struct Object {
    uint8_t pad00[0x1a0];
    BSTScrapHashMap<BSFixedString, Function*> EmptyState;                                   // 0x1a0
    BSTScrapHashMap<BSFixedString, BSTScrapHashMap<BSFixedString, Function*>*> States;      // 0x1d0
    unsigned int uiTotalStateFunctions;                                                     // 0x200
};
}

class CompiledScriptLoader {
protected:
    void VerifyFunctionSignatures(UnlinkedTypes::Object& arUnlinkedClass);

    void* pVtable;
    ErrorLogger& rErrorHandler; // +0x08
    IStore* pScriptStore;       // +0x10
};

void CompiledScriptLoader::VerifyFunctionSignatures(UnlinkedTypes::Object& arUnlinkedClass)
{
    BSTScrapHashMap<BSFixedString, BSFixedString> functionNames(arUnlinkedClass.uiTotalStateFunctions);

    typedef BSTScrapHashMap<BSFixedString, UnlinkedTypes::Function*>::Base FuncMapBase;
    typedef BSTScrapHashMap<BSFixedString, BSTScrapHashMap<BSFixedString, UnlinkedTypes::Function*>*>::Base StateMapBase;

    for (FuncMapBase::const_iterator it = arUnlinkedClass.EmptyState.kTable.begin();
         it != arUnlinkedClass.EmptyState.kTable.end();
         ++it)
    {
        BSFixedString sfunctionName;
        if (it.pCurr)
            sfunctionName = it.pCurr->key;
        functionNames.kTable.SetAt(sfunctionName, DAT_14671e948);
    }

    for (StateMapBase::const_iterator it = arUnlinkedClass.States.kTable.begin();
         it != arUnlinkedClass.States.kTable.end();
         ++it)
    {
        BSFixedString sstateName;
        BSTScrapHashMap<BSFixedString, UnlinkedTypes::Function*>* pState = 0;
        if (it.pCurr) {
            sstateName = it.pCurr->key;
            pState = it.pCurr->value;
        }

        for (FuncMapBase::const_iterator it2 = pState->kTable.begin();
             it2 != pState->kTable.end();
             ++it2)
        {
            BSFixedString sfuncName;
            UnlinkedTypes::Function* pFunc = 0;
            if (it2.pCurr) {
                sfuncName = it2.pCurr->key;
                pFunc = it2.pCurr->value;
            }

            BSFixedString sotherState;
            if (functionNames.kTable.GetAt(sfuncName, sotherState)) {
                UnlinkedTypes::Function* pOtherFunc = 0;
                if (sotherState == DAT_14671e948) {
                    if (FuncMapBase::Entry* p = arUnlinkedClass.EmptyState.kTable.FindEntry(sfuncName))
                        pOtherFunc = p->value;
                } else {
                    if (StateMapBase::Entry* ps = arUnlinkedClass.States.kTable.FindEntry(sotherState)) {
                        if (ps->value) {
                            if (FuncMapBase::Entry* p = ps->value->kTable.FindEntry(sfuncName))
                                pOtherFunc = p->value;
                        }
                    }
                }
                if (!pFunc->SignatureMatches(*pOtherFunc)) {
                    const char* pFile = pScriptStore->GetSourceName().QString();
                    rErrorHandler.PostError(
                        Internal::VerifySigLambda(sstateName, sotherState, sfuncName),
                        pFile,
                        ErrorLogger::ERR_ERROR);
                }
            } else {
                functionNames.kTable.Insert(sfuncName, sstateName);
            }
        }
    }
}
}
}   // namespace f4m_142723e00
