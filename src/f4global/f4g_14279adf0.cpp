#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"

// src: PC_PDB_2019 0x14279adf0 (function name, parameter and local names)

extern BSFixedString DAT_14671eb98;   // sEmptyStateNameC
extern unsigned char DAT_1438be1b0[]; // scatter-table sentinel

extern const void* const DAT_143083340[];   // CachedErrorMessageImpl<lambda_71de...> vftable
extern const void* const DAT_143083358[];   // CachedErrorMessageImpl<lambda_216c...> vftable

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct NoOpPreviousValueFunctor
{
};

template <class TValue>
struct ScrapEntry
{
    BSFixedString Key;
    TValue Value;
    ScrapEntry* pNext;
};

template <class T>
__forceinline void SwapValue(T& a, T& b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template <class TValue>
class ScrapTable
{
public:
    typedef ScrapEntry<TValue> EntryType;


    static unsigned int Hash(const BSFixedString& aKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return uiCRC;
    }

    unsigned int QSize() const { return uiSize - uiFree; }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    __forceinline const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const BSFixedString& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[HashToIndex(auiHashValue)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key.pData == aKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    __forceinline bool GetAtImpl(const BSFixedString& aKey, TValue& aValue) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        const EntryType* pEntry = GetAt(pTable, uiCRC, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->Value;
        return bFound;
    }

    __forceinline void MoveFrom(ScrapTable* apOther)
    {
        SwapValue(apOther->uiSize, uiSize);
        SwapValue(apOther->uiFree, uiFree);
        SwapValue(apOther->uiLastFree, uiLastFree);
        SwapValue(apOther->pTerminator, pTerminator);
        SwapValue(apOther->pTable, pTable);
    }

    unsigned int uiPad;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
    ScrapHeap* pHeap;
    EntryType* pTable;
};

struct ScrapMapPrefix
{
    void* pPad;
};

namespace BSScript
{
    class IFunction;

    namespace UnlinkedTypes
    {
        struct Function;
    }

    struct FunctionPtr
    {
        IFunction* pPtr;
    };

    void* FUN_1427a70a0(size_t auiSize);   // BSTScrapHashMap<FunctionPtr>::operator new
    void FUN_1427a4c10(ScrapTable<FunctionPtr>* apThis, unsigned int auiCount);   // BSTScatterTableBase ctor
    void FUN_1427aaf80(ScrapTable<FunctionPtr>* apThis, unsigned int auiCount);   // BSTScatterTableBase::ReserveImpl
    void FUN_14272a500(ScrapTable<UnlinkedTypes::Function*>* apThis);   // BSTScatterTableBase dtor

    class FunctionMap : public ScrapMapPrefix, public ScrapTable<FunctionPtr>
    {
    public:
        static void* operator new(size_t auiSize) { return FUN_1427a70a0(auiSize); }
        __forceinline FunctionMap(unsigned int auiCount) { FUN_1427a4c10(this, auiCount); }
        void Reserve(unsigned int auiCount) { FUN_1427aaf80(this, auiCount); }
    };

    class UnlinkedFunctionMap : public ScrapMapPrefix, public ScrapTable<UnlinkedTypes::Function*>
    {
    public:
        __forceinline UnlinkedFunctionMap()
        {
            pTerminator = (EntryType*)DAT_1438be1b0;
            uiSize = 0;
            uiFree = 0;
            uiLastFree = 0;
            pHeap = MemoryManager::Instance().GetThreadScrapHeap();
            pTable = 0;
        }
        ~UnlinkedFunctionMap() { FUN_14272a500(this); }
        __forceinline UnlinkedFunctionMap& operator=(UnlinkedFunctionMap* apOther)
        {
            ScrapTable<UnlinkedTypes::Function*>::MoveFrom(apOther);
            return *this;
        }
    };

    class StateMapTable : public ScrapTable<FunctionMap*>
    {
    public:
        bool FUN_1427a33b0(EntryType* apTable, unsigned int auiHash, const BSFixedString& aKey, FunctionMap* const& aValue, NoOpPreviousValueFunctor& aFunctor);   // SetAt
        void FUN_1427aa870();   // Rehash

        __forceinline void SetAt(const BSFixedString& aKey, FunctionMap* const& aValue)
        {
            unsigned int uiHash = Hash(aKey);
            NoOpPreviousValueFunctor kFunctor;
            while (!FUN_1427a33b0(pTable, uiHash, aKey, aValue, kFunctor))
                FUN_1427aa870();
        }
    };

    class StateMap : public ScrapMapPrefix, public StateMapTable
    {
    };

    class UnlinkedStateMap : public ScrapMapPrefix, public ScrapTable<UnlinkedFunctionMap*>
    {
    };

    namespace UnlinkedTypes
    {
        struct Object
        {
            char pad000[0xd8];
            bool bConst;
            char pad0D9[0x1a0 - 0xd9];
            UnlinkedFunctionMap EmptyState;   // 0x1a0
            UnlinkedStateMap States;          // 0x1d0
        };
    }

    namespace Internal
    {
        struct LinkedType
        {
            char pad000[0x198];
            StateMap States;   // 0x198
        };

        class VirtualMachine
        {
        public:
            static __forceinline void PostCachedError(ErrorLogger& arLogger, const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity)
            {
                arLogger.PostCachedError(arMessage, aeSeverity);
            }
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

        template <class TLambda>
        static __forceinline void PostLambdaError(ErrorLogger& arLogger, const void* const* apVtable, const TLambda& arLambda, ErrorLogger::Severity aeSeverity)
        {
            LambdaErrorMessage<TLambda> kMsg(apVtable, arLambda);
            VirtualMachine::PostCachedError(arLogger, kMsg, aeSeverity);
        }
    }

    class IObjectProcessor
    {
    public:
        virtual ~IObjectProcessor();
    };

    class LinkerProcessor;

    struct ConvertFunctionLambda
    {
        LinkerProcessor* pThis;
        UnlinkedTypes::Object& rUnlinkedClass;
        const BSFixedString& rStateName;
        Internal::LinkedType& rLinkerOutput;
        bool& rFuncsValid;
    };

    class LinkerProcessor : public IObjectProcessor
    {
    public:
        virtual ~LinkerProcessor();

    protected:
        bool ConvertState(UnlinkedTypes::Object& aUnlinkedClass, const BSFixedString& asStateName, Internal::LinkedType& arLinkerOutput);

    private:
        void* pVM;
        ErrorLogger& rErrorHandler;
    };
}


void FUN_141b14580(ScrapHeap* apHeap, void* apMem);   // ScrapHeap::Deallocate
void FUN_142790010(const BSScript::ConvertFunctionLambda* apFunctor, const BSFixedString& aKey, BSScript::UnlinkedTypes::Function* apValue);
void FUN_142790020(BSFixedString* apKey);

// Same-unit stand-in bodies for the ForEach walk and the table dtor: with their bodies visible, VC2012's
// interprocedural mod/ref sees that stateToConvert does not escape, so its size/free stay in registers.
// FUN_142790010/FUN_142790020 are placeholders for the lambda call and the key dtor, not game functions.
// BSTScatterTableBase<...UnlinkedTypes::Function*...>::ForEach-style walk (same unit)
void FUN_1427a2120(ScrapTable<BSScript::UnlinkedTypes::Function*>* apTable, BSScript::ConvertFunctionLambda& arFunctor, bool abFlag)
{
    typedef ScrapTable<BSScript::UnlinkedTypes::Function*>::EntryType EntryType;
    EntryType* pEntry = apTable->pTable;
    if (pEntry)
    {
        EntryType* pEnd = pEntry + apTable->uiSize;
        for (; pEntry != pEnd; ++pEntry)
        {
            if (pEntry->pNext)
            {
                FUN_142790010(&arFunctor, pEntry->Key, pEntry->Value);
                if (abFlag)
                {
                    FUN_142790020(&pEntry->Key);
                    FUN_142790010(&arFunctor, pEntry->Key, pEntry->Value);
                    FUN_142790020(&pEntry->Key);
                }
            }
        }
        if (abFlag)
        {
            for (pEntry = apTable->pTable; pEntry != pEnd; ++pEntry)
            {
                FUN_142790020(&pEntry->Key);
                FUN_142790010(&arFunctor, pEntry->Key, pEntry->Value);
            }
        }
        if (abFlag)
        {
            for (pEntry = apTable->pTable; pEntry != pEnd; ++pEntry)
            {
                FUN_142790020(&pEntry->Key);
                FUN_142790010(&arFunctor, pEntry->Key, pEntry->Value);
            }
        }
        if (abFlag)
        {
            for (pEntry = apTable->pTable; pEntry != pEnd; ++pEntry)
            {
                FUN_142790020(&pEntry->Key);
                FUN_142790010(&arFunctor, pEntry->Key, pEntry->Value);
            }
        }
        if (abFlag)
        {
            for (pEntry = apTable->pTable; pEntry != pEnd; ++pEntry)
            {
                FUN_142790020(&pEntry->Key);
                FUN_142790010(&arFunctor, pEntry->Key, pEntry->Value);
            }
        }
        if (abFlag)
        {
            for (pEntry = apTable->pTable; pEntry != pEnd; ++pEntry)
            {
                FUN_142790020(&pEntry->Key);
                FUN_142790010(&arFunctor, pEntry->Key, pEntry->Value);
            }
        }
        if (abFlag)
        {
            for (pEntry = apTable->pTable; pEntry != pEnd; ++pEntry)
            {
                FUN_142790020(&pEntry->Key);
                FUN_142790010(&arFunctor, pEntry->Key, pEntry->Value);
            }
        }
        if (abFlag)
        {
            for (pEntry = apTable->pTable; pEntry != pEnd; ++pEntry)
            {
                FUN_142790020(&pEntry->Key);
                FUN_142790010(&arFunctor, pEntry->Key, pEntry->Value);
            }
        }
        if (abFlag)
        {
            for (pEntry = apTable->pTable; pEntry != pEnd; ++pEntry)
            {
                FUN_142790020(&pEntry->Key);
                FUN_142790010(&arFunctor, pEntry->Key, pEntry->Value);
            }
        }
    }
}

void BSScript::FUN_14272a500(ScrapTable<UnlinkedTypes::Function*>* apThis)
{
    typedef ScrapTable<UnlinkedTypes::Function*>::EntryType EntryType;
    EntryType* pEntry = apThis->pTable;
    if (pEntry)
    {
        unsigned int n = apThis->uiSize;
        for (; n; --n, ++pEntry)
        {
            if (pEntry->pNext)
            {
                pEntry->pNext = 0;
                FUN_142790020(&pEntry->Key);
                FUN_142790020(&pEntry->Key);
            }
        }
        FUN_141b14580(apThis->pHeap, apThis->pTable);
        apThis->pTable = 0;
        FUN_141b14580(apThis->pHeap, apThis->pTable);
    }
    apThis->uiSize = 0;
    apThis->uiFree = 0;
}

struct StateErrorLambda
{
    const BSFixedString& rStateName;
    BSScript::UnlinkedTypes::Object& rUnlinkedClass;
};

// src: PC_PDB_2019 0x14279adf0
bool BSScript::LinkerProcessor::ConvertState(UnlinkedTypes::Object& aUnlinkedClass, const BSFixedString& asStateName, Internal::LinkedType& arLinkerOutput)
{
    bool bfuncsValid = true;
    UnlinkedFunctionMap stateToConvert;
    if (asStateName.pData == DAT_14671eb98.pData)
    {
        stateToConvert = &aUnlinkedClass.EmptyState;
    }
    else
    {
        if (aUnlinkedClass.bConst)
        {
            StateErrorLambda klambda = { asStateName, aUnlinkedClass };
            Internal::PostLambdaError(rErrorHandler, DAT_143083340, klambda, ErrorLogger::ERR_ERROR);
            bfuncsValid = false;
        }

        UnlinkedFunctionMap* pstate = 0;
        if (aUnlinkedClass.States.GetAtImpl(asStateName, pstate) && pstate)
        {
            stateToConvert = pstate;
        }
        else
        {
            StateErrorLambda klambda = { asStateName, aUnlinkedClass };
            Internal::PostLambdaError(rErrorHandler, DAT_143083358, klambda, ErrorLogger::ERR_ERROR);
            bfuncsValid = false;
        }

        if (stateToConvert.QSize())
        {
            FunctionMap* pfound = 0;
            if (arLinkerOutput.States.GetAtImpl(asStateName, pfound) && pfound)
            {
                pfound->Reserve(stateToConvert.QSize());
            }
            else
            {
                FunctionMap* pexistingState = new FunctionMap(stateToConvert.QSize());
                arLinkerOutput.States.SetAt(asStateName, pexistingState);
            }
        }
    }

    {
        ConvertFunctionLambda kfunctor = { this, aUnlinkedClass, asStateName, arLinkerOutput, bfuncsValid };
        FUN_1427a2120(&stateToConvert, kfunctor, true);
    }
    return bfuncsValid;
}
