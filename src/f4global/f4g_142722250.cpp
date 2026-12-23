#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"
#include <new>
#include <string.h>

// src: PC_PDB_2019 0x142722250

extern unsigned char DAT_1438be1a8[];           // scatter-table sentinel (deadbeef)
extern const void* const DAT_14307d458[];       // CachedErrorMessageImpl<lambda_c7ee88db...> vtable
extern const void* const DAT_14307d470[];       // CachedErrorMessageImpl<lambda_eb086da3...> vtable

void FUN_141b14580(ScrapHeap* apHeap, void* apMem); // ScrapHeap::Deallocate
void* FUN_141b141d0(ScrapHeap* apHeap, size_t auiSize, size_t auiAlign); // ScrapHeap::Allocate

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCrc, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual int Seek(__int64 aiPosition, int aiSeekMode) const = 0;
    virtual unsigned int Read(unsigned __int64 auiSize, void* apData) const = 0;
    virtual unsigned int Write(unsigned __int64 auiSize, const void* apData);
};

// Q14: Single-field wrapper around the swap temporary matches the scalar-replaced register/store order in DocStringMap::MoveFrom.
template <class T>
__forceinline void SwapValue(T& a, T& b)
{
    struct S { T v; } tmp; tmp.v = a;
    a = b;
    b = tmp.v;
}

struct NoOpPreviousValueFunctor
{
    template <class TVal>
    __forceinline void operator()(TVal& arPrev, const TVal& arNew) const
    {
        arPrev = arNew;
    }
};

template <class TValue>
struct ScrapKV
{
    __forceinline ScrapKV(const BSFixedString& arKey, const TValue& arValue)
        : Key(arKey), Value(arValue)
    {
    }
    BSFixedString Key;
    TValue Value;
};

template <class TValue>
struct ScrapEntry
{
    ScrapKV<TValue> KV;
    ScrapEntry* pNext;
};

template <class TValue>
class ScrapTable
{
public:
    typedef ScrapEntry<TValue> EntryType;
    typedef ScrapKV<TValue> KVType;

    static __forceinline unsigned int Hash(const BSFixedString& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiCRC;
    }

    __forceinline EntryType* GetNewEntry(EntryType* apTable)
    {
        EntryType* pEmpty = 0;
        if (uiFree)
        {
            do
            {
                // Q14: Separate decrement and mask statements match the original free-list index update scheduling.
                --uiLastFree;
                uiLastFree &= (uiSize - 1);
                EntryType* pSlot = &apTable[uiLastFree];
                if (!pSlot->pNext)
                    pEmpty = pSlot;
            } while (!pEmpty);
            --uiFree;
        }
        return pEmpty;
    }

    template <class TFunctor>
    __forceinline bool SetAtInline(EntryType* apTable, unsigned int auiHash, const BSFixedString& arKey, const TValue& arValue, TFunctor& arFunctor)
    {
        if (!apTable)
            return false;
        EntryType* pEntry = &apTable[auiHash & (uiSize - 1)];
        if (!pEntry->pNext)
        {
            new (&pEntry->KV) KVType(arKey, arValue);
            --uiFree;
            pEntry->pNext = pTerminator;
            return true;
        }
        EntryType* pProbe = pEntry;
        do
        {
            if (pProbe->KV.Key.pData == arKey.pData)
            {
                arFunctor(pProbe->KV.Value, arValue);
                return true;
            }
            pProbe = pProbe->pNext;
        } while (pProbe != pTerminator);

        EntryType* pNew = GetNewEntry(apTable);
        if (!pNew)
            return false;
        unsigned int uiExistingHash = Hash(pEntry->KV.Key);
        EntryType* pBucket = &apTable[uiExistingHash & (uiSize - 1)];
        if (pEntry == pBucket)
        {
            EntryType* pOldNext = pEntry->pNext;
            new (&pNew->KV) KVType(arKey, arValue);
            pNew->pNext = pOldNext;
            pEntry->pNext = pNew;
        }
        else
        {
            EntryType* pPrev = pBucket;
            while (pPrev->pNext != pEntry)
                pPrev = pPrev->pNext;
            memcpy_s(pNew, sizeof(EntryType), pEntry, sizeof(EntryType));
            pPrev->pNext = pNew;
            new (&pEntry->KV) KVType(arKey, arValue);
            pEntry->pNext = pTerminator;
        }
        return true;
    }

    __forceinline void MoveFrom(ScrapTable* apOther)
    {
        unsigned int tSize = apOther->uiSize; apOther->uiSize = uiSize; uiSize = tSize;
        unsigned int tFree = apOther->uiFree; apOther->uiFree = uiFree; uiFree = tFree;
        unsigned int tLast = apOther->uiLastFree; apOther->uiLastFree = uiLastFree; uiLastFree = tLast;
        EntryType* tTerm = apOther->pTerminator; apOther->pTerminator = pTerminator; pTerminator = tTerm;
        EntryType* tTab = apOther->pTable; apOther->pTable = pTable; pTable = tTab;
    }

    unsigned int uiPad;         // 0x00
    unsigned int uiSize;        // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiLastFree;    // 0x0C
    EntryType* pTerminator;     // 0x10
    ScrapHeap* pHeap;           // 0x18
    EntryType* pTable;          // 0x20
};

struct ScrapMapPrefix
{
    void* pPad;
};

namespace BSScript
{
    class IStore : public BSStorage
    {
    public:
        virtual bool Open(const char* apFileName) = 0;          // 0x30
        virtual void Close() = 0;                               // 0x38
        virtual const BSFixedString& StoreName() const = 0;     // 0x40
        virtual bool GetIsOpen() const = 0;                     // 0x48
        virtual bool GetIsGood() const = 0;                     // 0x50
        virtual bool GetIsEOS() const = 0;                      // 0x58
    };

    namespace ByteCode
    {
        // Q14: 4-byte alignment matches the ABI/stack packing of ByteCode::Argument inside ReadStruct (12 bytes).
        class __declspec(align(4)) Argument
        {
        public:
            enum Type
            {
                kNone = 0,
                kIdentifier = 1,
                kString = 2,
                kInt = 3,
                kFloat = 4,
                kBool = 5,
                kLocalVar = 6,
                kMemberVar = 7,
                kStackSelf = 8
            };

            // Q14: Zeroing cValBuffer then storing 0 as int matches the default Argument initialization sequence.
            __forceinline Argument() : kType(kNone)
            {
                memset(cValBuffer, 0, sizeof(cValBuffer));
                *reinterpret_cast<int*>(cValBuffer) = 0;
            }

            __forceinline Argument(const Argument& arOther)
            {
                kType = arOther.kType;
                memset(cValBuffer, 0, sizeof(cValBuffer));
                switch (kType)
                {
                case kIdentifier:
                case kString:
                case kStackSelf:
                    new (reinterpret_cast<void*>(cValBuffer)) BSFixedString(*reinterpret_cast<const BSFixedString*>(arOther.cValBuffer));
                    break;
                case kNone:
                case kInt:
                case kBool:
                case kLocalVar:
                case kMemberVar:
                    *reinterpret_cast<int*>(cValBuffer) = *reinterpret_cast<const int*>(arOther.cValBuffer);
                    break;
                case kFloat:
                    *reinterpret_cast<float*>(cValBuffer) = *reinterpret_cast<const float*>(arOther.cValBuffer);
                    break;
                default:
                    break;
                }
            }

            __forceinline ~Argument()
            {
                if (kType == kIdentifier || kType == kString || kType == kStackSelf)
                    reinterpret_cast<BSFixedString*>(cValBuffer)->~BSFixedString();
            }

            Argument& operator=(const Argument& arOther);

            int kType;              // 0x0
            char cValBuffer[8];     // 0x4
        };
    }

    namespace UnlinkedTypes
    {
        struct Object;

        struct ObjVariable
        {
            __forceinline ObjVariable() : uiUserFlags(0), bIsConst(false) {}

            BSFixedString sType;        // 0x0
            unsigned int uiUserFlags;   // 0x8
            bool bIsConst;              // 0xC
        };
    }
}

// External docStrings scatter table functions
void FUN_14170b1a0(ScrapTable<BSFixedString>* apThis, unsigned int auiCount);
void FUN_14170c100(ScrapTable<BSFixedString>* apThis);
void FUN_14170e7a0(ScrapTable<BSFixedString>* apThis);
bool FUN_14170a920(ScrapTable<BSFixedString>* apThis, ScrapTable<BSFixedString>::EntryType* apTable, unsigned int auiHash, const BSFixedString& arKey, const BSFixedString& arVal, NoOpPreviousValueFunctor& arFunctor);

// Same-TU non-inlined bodies for variables and initialValueMap
// @f4-second-body 0x142728d90
void FUN_142728d90(ScrapTable<BSScript::UnlinkedTypes::ObjVariable>* apThis, unsigned int auiCount)
{
    typedef ScrapTable<BSScript::UnlinkedTypes::ObjVariable>::EntryType EntryType;
    apThis->uiSize = 0;
    apThis->uiFree = 0;
    apThis->uiLastFree = 0;
    apThis->pTerminator = reinterpret_cast<EntryType*>(DAT_1438be1a8);
    apThis->pHeap = MemoryManager::Instance().GetThreadScrapHeap();
    apThis->pTable = 0;
    if (auiCount)
    {
        unsigned int n = 8;
        while (n < auiCount) n <<= 1;
        EntryType* pMem = static_cast<EntryType*>(FUN_141b141d0(apThis->pHeap, n * sizeof(EntryType), 8));
        if (pMem)
        {
            for (unsigned int i = 0; i < n; ++i) pMem[i].pNext = 0;
            apThis->pTable = pMem;
            apThis->uiSize = n;
            apThis->uiFree = n;
            apThis->uiLastFree = n;
        }
    }
}

// @f4-second-body 0x14272e840
void FUN_14272e840(ScrapTable<BSScript::UnlinkedTypes::ObjVariable>* apThis)
{
    typedef ScrapTable<BSScript::UnlinkedTypes::ObjVariable>::EntryType EntryType;
    unsigned int uiNewSize = apThis->uiSize ? (apThis->uiSize << 1) : 8;
    EntryType* pNew = static_cast<EntryType*>(FUN_141b141d0(apThis->pHeap, uiNewSize * sizeof(EntryType), 8));
    if (pNew)
    {
        for (unsigned int i = 0; i < uiNewSize; ++i) pNew[i].pNext = 0;
        EntryType* pOld = apThis->pTable;
        unsigned int uiOldSize = apThis->uiSize;
        apThis->pTable = pNew;
        apThis->uiSize = uiNewSize;
        apThis->uiFree = uiNewSize;
        apThis->uiLastFree = uiNewSize;
        apThis->pTerminator = reinterpret_cast<EntryType*>(DAT_1438be1a8);
        if (pOld)
        {
            for (unsigned int i = 0; i < uiOldSize; ++i)
            {
                if (pOld[i].pNext)
                {
                    pOld[i].KV.Key.~BSFixedString();
                    pOld[i].KV.Value.sType.~BSFixedString();
                }
            }
            FUN_141b14580(apThis->pHeap, pOld);
        }
    }
}

// @f4-second-body 0x14272a5a0
void FUN_14272a5a0(ScrapTable<BSScript::UnlinkedTypes::ObjVariable>* apThis)
{
    typedef ScrapTable<BSScript::UnlinkedTypes::ObjVariable>::EntryType EntryType;
    EntryType* pEntry = apThis->pTable;
    if (pEntry)
    {
        for (unsigned int i = 0; i < apThis->uiSize; ++i)
        {
            if (pEntry[i].pNext)
            {
                pEntry[i].pNext = 0;
                pEntry[i].KV.Key.~BSFixedString();
                pEntry[i].KV.Value.sType.~BSFixedString();
            }
        }
        FUN_141b14580(apThis->pHeap, pEntry);
        apThis->pTable = 0;
    }
    apThis->uiSize = 0;
    apThis->uiFree = 0;
    apThis->uiLastFree = 0;
}

// @f4-second-body 0x14272e910
void FUN_14272e910(ScrapTable<BSScript::ByteCode::Argument>* apThis)
{
    typedef ScrapTable<BSScript::ByteCode::Argument>::EntryType EntryType;
    unsigned int uiNewSize = apThis->uiSize ? (apThis->uiSize << 1) : 8;
    EntryType* pNew = static_cast<EntryType*>(FUN_141b141d0(apThis->pHeap, uiNewSize * sizeof(EntryType), 8));
    if (pNew)
    {
        for (unsigned int i = 0; i < uiNewSize; ++i) pNew[i].pNext = 0;
        EntryType* pOld = apThis->pTable;
        unsigned int uiOldSize = apThis->uiSize;
        apThis->pTable = pNew;
        apThis->uiSize = uiNewSize;
        apThis->uiFree = uiNewSize;
        apThis->uiLastFree = uiNewSize;
        apThis->pTerminator = reinterpret_cast<EntryType*>(DAT_1438be1a8);
        if (pOld)
        {
            for (unsigned int i = 0; i < uiOldSize; ++i)
            {
                if (pOld[i].pNext)
                {
                    pOld[i].KV.Key.~BSFixedString();
                    pOld[i].KV.Value.~Argument();
                }
            }
            FUN_141b14580(apThis->pHeap, pOld);
        }
    }
}

// @f4-second-body 0x14272a660
void FUN_14272a660(ScrapTable<BSScript::ByteCode::Argument>* apThis)
{
    typedef ScrapTable<BSScript::ByteCode::Argument>::EntryType EntryType;
    EntryType* pEntry = apThis->pTable;
    if (pEntry)
    {
        for (unsigned int i = 0; i < apThis->uiSize; ++i)
        {
            if (pEntry[i].pNext)
            {
                pEntry[i].pNext = 0;
                pEntry[i].KV.Key.~BSFixedString();
                pEntry[i].KV.Value.~Argument();
            }
        }
        FUN_141b14580(apThis->pHeap, pEntry);
        apThis->pTable = 0;
    }
    apThis->uiSize = 0;
    apThis->uiFree = 0;
    apThis->uiLastFree = 0;
}

class VariableMap : public ScrapMapPrefix, public ScrapTable<BSScript::UnlinkedTypes::ObjVariable>
{
public:
    __forceinline VariableMap(unsigned int auiCount)
    {
        FUN_142728d90(this, auiCount);
    }
    __forceinline ~VariableMap()
    {
        FUN_14272a5a0(this);
    }

    // Q14: Split VariableMap insert helper keeps the 64-bit mask materialization and spill at [rbp+0x80] matching the original.
    template <class TFunctor>
    __forceinline bool SetAtVar(EntryType* apTable, unsigned int auiHash, const BSFixedString& arKey, const BSScript::UnlinkedTypes::ObjVariable& arValue, TFunctor& arFunctor)
    {
        if (!apTable)
            return false;
        unsigned __int64 uiMask = uiSize - 1;
        EntryType* pEntry = &apTable[auiHash & uiMask];
        if (!pEntry->pNext)
        {
            new (&pEntry->KV) KVType(arKey, arValue);
            --uiFree;
            pEntry->pNext = pTerminator;
            return true;
        }
        EntryType* pProbe = pEntry;
        do
        {
            if (pProbe->KV.Key.pData == arKey.pData)
            {
                arFunctor(pProbe->KV.Value, arValue);
                return true;
            }
            pProbe = pProbe->pNext;
        } while (pProbe != pTerminator);

        EntryType* pNew = GetNewEntry(apTable);
        if (!pNew)
            return false;
        unsigned int uiExistingHash = Hash(pEntry->KV.Key);
        EntryType* pBucket = &apTable[uiExistingHash & uiMask];
        if (pEntry == pBucket)
        {
            EntryType* pOldNext = pEntry->pNext;
            new (&pNew->KV) KVType(arKey, arValue);
            pNew->pNext = pOldNext;
            pEntry->pNext = pNew;
        }
        else
        {
            EntryType* pPrev = pBucket;
            while (pPrev->pNext != pEntry)
                pPrev = pPrev->pNext;
            memcpy_s(pNew, sizeof(EntryType), pEntry, sizeof(EntryType));
            pPrev->pNext = pNew;
            new (&pEntry->KV) KVType(arKey, arValue);
            pEntry->pNext = pTerminator;
        }
        return true;
    }

    // Q14: Calling Hash(arKey) hoists uiHash into an allocator candidate (r12d at +0x02a3/+0x02b8), matching the original.
    template <class TFunctor>
    __forceinline void SetAt(const BSFixedString& arKey, const BSScript::UnlinkedTypes::ObjVariable& arValue, TFunctor& arFunctor)
    {
        unsigned int uiHash = Hash(arKey);
        while (!SetAtVar(pTable, uiHash, arKey, arValue, arFunctor))
            FUN_14272e840(this);
    }
};

class InitialValueMap : public ScrapMapPrefix, public ScrapTable<BSScript::ByteCode::Argument>
{
public:
    __forceinline InitialValueMap()
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
        pTerminator = reinterpret_cast<EntryType*>(DAT_1438be1a8);
        pHeap = MemoryManager::Instance().GetThreadScrapHeap();
        pTable = 0;
    }
    __forceinline ~InitialValueMap()
    {
        FUN_14272a660(this);
    }

    __forceinline void SetAt(const BSFixedString& arKey, const BSScript::ByteCode::Argument& arValue)
    {
        NoOpPreviousValueFunctor kFunctor;
        unsigned int uiHash = Hash(arKey);
        while (!SetAtInline(pTable, uiHash, arKey, arValue, kFunctor))
            FUN_14272e910(this);
    }
};

class DocStringMap : public ScrapMapPrefix, public ScrapTable<BSFixedString>
{
public:
    __forceinline DocStringMap(unsigned int auiCount)
    {
        FUN_14170b1a0(this, auiCount);
    }
    __forceinline ~DocStringMap()
    {
        FUN_14170c100(this);
    }

    __forceinline void SetAt(const BSFixedString& arKey, const BSFixedString& arValue)
    {
        NoOpPreviousValueFunctor kFunctor;
        unsigned int uiHash = Hash(arKey);
        if (!FUN_14170a920(this, pTable, uiHash, arKey, arValue, kFunctor))
        {
            do
            {
                FUN_14170e7a0(this);
            } while (!FUN_14170a920(this, pTable, uiHash, arKey, arValue, kFunctor));
        }
    }

    __forceinline void MoveFrom(DocStringMap* apOther)
    {
        SwapValue(uiSize, apOther->uiSize);
        SwapValue(uiFree, apOther->uiFree);
        SwapValue(uiLastFree, apOther->uiLastFree);
        SwapValue(pTerminator, apOther->pTerminator);
        SwapValue(pTable, apOther->pTable);
    }
};

namespace BSScript
{
    namespace UnlinkedTypes
    {
        struct ObjStruct
        {
            ObjStruct();
            static __forceinline void* operator new(size_t auiSize)
            {
                return MemoryManager::Instance().Allocate(auiSize, 0, false);
            }

            VariableMap Variables;              // 0x00
            InitialValueMap InitialValues;      // 0x30
            DocStringMap DocStrings;            // 0x60
        };
    }

    namespace Internal
    {
        class VirtualMachine
        {
        public:
            static __forceinline void PostCachedError(ErrorLogger& arLogger, const ICachedErrorMessage& arMessage, const char* apFile, ErrorLogger::Severity aeSeverity)
            {
                arLogger.PostCachedError(arMessage, apFile, aeSeverity);
            }
        };

        class ReadableStringTable
        {
        public:
            bool ReadString(const BSStorage& arStorage, BSFixedString& arString) const;

            void* spScrapPages;
            void* spEntries;
            int IndexSize;
            int unknown014;
        };

        template <class TLambda>
        class __declspec(novtable) LambdaErrorHead : public ICachedErrorMessage
        {
        public:
            __forceinline LambdaErrorHead(const void* const* apVtable, const TLambda& arLambda)
            {
                *reinterpret_cast<const void* const**>(this) = apVtable;
                pLambda = &arLambda;
            }
            const TLambda* pLambda;
        };

        template <class TLambda>
        class __declspec(novtable) LambdaErrorMessage : public LambdaErrorHead<TLambda>
        {
        public:
            __forceinline LambdaErrorMessage(const void* const* apVtable, const TLambda& arLambda)
                : LambdaErrorHead<TLambda>(apVtable, arLambda)
            {
            }
            virtual void GetErrorMsg(BSFixedString& arMessage) const;
            BSFixedString sCachedValue;
        };
    }

    struct StructVarErrorLambda
    {
        StructVarErrorLambda(BSFixedString& a, BSFixedString& b, const BSFixedString& c)
            : rsname(a), rarsName(b), rasObjName(c) {}
        BSFixedString& rsname;
        BSFixedString& rarsName;
        const BSFixedString& rasObjName;
    };

    class ILoader
    {
    public:
        virtual ~ILoader();
    };

    class CompiledScriptLoader : public ILoader
    {
    protected:
        bool ReadStruct(const BSFixedString& asObjName, BSFixedString& arsName, UnlinkedTypes::ObjStruct*& arpStruct);
        bool ReadVariable(BSFixedString& arsName, UnlinkedTypes::ObjVariable& arVar, ByteCode::Argument& arInitialValue, bool abDocString, BSFixedString& arsDocString);
        bool VersionOlderThan(unsigned char ucMajor, unsigned char ucMinor);

        static __forceinline void PostStringError(ErrorLogger& arLogger, const char* apMsg, const char* apFile)
        {
            Internal::CachedErrorMessageImpl<const char*> kMsg(apMsg);
            Internal::VirtualMachine::PostCachedError(arLogger, kMsg, apFile, ErrorLogger::ERR_FATAL);
        }

        template <class TLambda>
        static __forceinline void PostLambdaError(ErrorLogger& arLogger, const void* const* apVtable, const TLambda& arLambda, const char* apFile)
        {
            Internal::LambdaErrorMessage<TLambda> kMsg(apVtable, arLambda);
            Internal::VirtualMachine::PostCachedError(arLogger, kMsg, apFile, ErrorLogger::ERR_ERROR);
        }

        ErrorLogger& rErrorHandler;                 // 0x08
        IStore* pScriptStore;                       // 0x10
        Internal::ReadableStringTable StringTable;  // 0x18
        unsigned char ucFileMajorVersion;           // 0x30
        unsigned char ucFileMinorVersion;           // 0x31
        unsigned char ucLoadFlags;                  // 0x32
    };
}

struct DuplicateVarFunctor
{
    bool& rbDuplicate;
    __forceinline DuplicateVarFunctor(bool& rb) : rbDuplicate(rb) {}
    __forceinline void operator()(BSScript::UnlinkedTypes::ObjVariable&, const BSScript::UnlinkedTypes::ObjVariable&) const
    {
        rbDuplicate = true;
    }
};

// src: PC_PDB_2019 0x142722250
bool BSScript::CompiledScriptLoader::ReadStruct(const BSFixedString& asObjName, BSFixedString& arsName, UnlinkedTypes::ObjStruct*& arpStruct)
{
    bool bResult = true;
    if (!StringTable.ReadString(*pScriptStore, arsName))
    {
        PostStringError(rErrorHandler, "Error reading struct name from store.", pScriptStore->StoreName().QString());
        bResult = false;
    }

    unsigned short uiVariableCount = 0;
    if (bResult)
    {
        // Q14: Direct Read call avoids two extra inline-wrapper frame keys so the mask/hash operand sort at +0x06f8 matches the original.
        __declspec(align(8)) unsigned short kTmp;
        if (pScriptStore->Read(sizeof(unsigned short), &kTmp) == 0)
        {
            uiVariableCount = kTmp;
        }
        else
        {
            PostStringError(rErrorHandler, "Error reading struct variable count from store.", pScriptStore->StoreName().QString());
            bResult = false;
        }
    }

    VariableMap variables(uiVariableCount);
    InitialValueMap initialValueMap;
    DocStringMap docStrings(uiVariableCount);

    for (unsigned int uiIndex = 0; bResult && uiIndex < uiVariableCount; ++uiIndex)
    {
        BSFixedString sname;
        UnlinkedTypes::ObjVariable objVar;
        ByteCode::Argument initialValue;
        BSFixedString sdocString;
        if (ReadVariable(sname, objVar, initialValue, !VersionOlderThan(3, 8), sdocString))
        {
            bool bDuplicate = false;
            DuplicateVarFunctor kDup(bDuplicate);
            variables.SetAt(sname, objVar, kDup);
            if (bDuplicate)
            {
                const char* pFile = pScriptStore->StoreName().QString();
                PostLambdaError(rErrorHandler, DAT_14307d458, StructVarErrorLambda(sname, arsName, asObjName), pFile);
            }
            else
            {
                if (initialValue.kType != ByteCode::Argument::kNone)
                {
                    if (initialValue.kType == ByteCode::Argument::kIdentifier)
                    {
                        const char* pFile = pScriptStore->StoreName().QString();
                        PostLambdaError(rErrorHandler, DAT_14307d470, StructVarErrorLambda(sname, arsName, asObjName), pFile);
                    }
                    else
                    {
                        initialValueMap.SetAt(sname, initialValue);
                    }
                }
                if (sdocString.QLength() != 0)
                {
                    docStrings.SetAt(sname, sdocString);
                }
            }
        }
        else
        {
            bResult = false;
        }
    }

    if (bResult)
    {
        arpStruct = new UnlinkedTypes::ObjStruct();
        // Q14: Caching sub-object pointers raises maxlive in this block from 63 to 65 so pTable outranks hoisted uiHash (r12d/rbx/bl).
        VariableMap* pV = &arpStruct->Variables;
        pV->MoveFrom(&variables);
        InitialValueMap* pIV = &arpStruct->InitialValues;
        pIV->MoveFrom(&initialValueMap);
        arpStruct->DocStrings.MoveFrom(&docStrings);
    }
    else
    {
        arpStruct = 0;
    }

    return bResult;
}
