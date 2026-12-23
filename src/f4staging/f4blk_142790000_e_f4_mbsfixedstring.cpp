// src/f4staging/f4blk_142790000_e_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"

// @f4 0x14279e660
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_14279e660 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// Private types of the script linker's struct-name table (not in shared headers; Q5 advisory).

// Q5: private stand-in; src: reasoned

// src: PDB 1.10.155
struct IComplexType : BSIntrusiveRefCounted
{
    virtual ~IComplexType();
    virtual unsigned int GetRawType() const = 0;
};
struct StructTypeInfo : IComplexType
{
    virtual ~StructTypeInfo();
    virtual unsigned int GetRawType() const;
    char pad10[0x58];
    int iFlags;
};
// Q5: private stand-in; src: reasoned
template <class T>
class SmartPtr
{
public:
    T* p;

    SmartPtr() : p(nullptr) {}

    operator bool() const { return p != nullptr; }
    T* operator->() const { return p; }
    operator T*() const { return p; }

    static T* Acquire(T* ptr)
    {
        if (ptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&ptr->uiRefCount));
        return ptr;
    }
    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->uiRefCount)) == 0)
            delete ptr;
    }

    SmartPtr& operator=(const SmartPtr& owner)
    {
        if (owner.p != p)
        {
            T* pOld = p;
            T* ap = owner.p;
            Acquire(owner.p);
            p = ap;
            Release(pOld);
        }
        return *this;
    }

    ~SmartPtr()
    {
        Release(p);
    }
};

// Q5: private stand-in; src: reasoned
struct ScatterEntry
{
    BSStringPool::Entry* pKey;   // +0
    SmartPtr<StructTypeInfo> pValue;      // +8
    ScatterEntry* pNext;         // +0x10
};

// Q5: private stand-in; src: reasoned
struct ScatterTable
{
    char pad0[0xc];
    unsigned int uiCapacity;      // +0xc
    char pad10[8];
    ScatterEntry* pTerminator;    // +0x18
    char pad20[8];
    ScatterEntry* pEntries;       // +0x28
};

// Q5: private stand-in; src: reasoned
struct LinkerProcessor
{
    char pad0[0x98];
    ScatterTable* pStructTypes;   // +0x98
};

// Q5: private stand-in; src: reasoned
struct UnlinkedObject
{
    char pad0[0xc0];
    BSFixedString sName;          // +0xc0
};

// Q5: private stand-in; src: reasoned
struct VarTableSub
{
    unsigned int uiVarType;       // +0 (+8 of ObjStruct)
    unsigned int uiSize;          // +4 (+0xc of ObjStruct)
    unsigned int uiFree;          // +8 (+0x10 of ObjStruct)
};

// Q5: private stand-in; src: reasoned
struct ObjStruct
{
    char pad0[8];
    VarTableSub varTable;         // +8
};

// Q5: private stand-in; src: reasoned
struct ObjVariable
{
    void* pName;                  // +0
};

// Q5: private stand-in; src: reasoned
struct VarNameArray
{
    const ObjVariable* pBuffer;   // +0
    char pad8[8];
    unsigned int iSize;           // +0x10

    bool empty() const { return iSize == 0; }
    const ObjVariable* begin() const { return empty() ? nullptr : pBuffer; }
    const ObjVariable* end() const { return empty() ? nullptr : pBuffer + iSize; }
};

// Q5: private stand-in; src: reasoned
struct StructOrderInfo
{
    char pad0[0x18];
    VarNameArray VarNamesA;       // +0x18
};

// Q5: private stand-in; src: reasoned
struct ScrapNode
{
    char pad0[0x30];
    void* pFirstNode;             // +0x30
    char pad38[0x30];
    unsigned int uiUsedEntries;   // +0x68
};

// Q5: private stand-in; src: reasoned
void FUN_142700b40(void* pPolicy);
struct ScrapSet
{
    ~ScrapSet() { FUN_142700b40(this); }
    char allocBase[8];            // +0
    unsigned int uiCount;         // +8
    unsigned int uiFlags;         // +0xc
    ScrapNode* pAvailNodes;       // +0x10
    ScrapNode* pRoot;             // +0x18
};

// Q5: private stand-in; src: reasoned
struct AddVarFunctor
{
    ObjStruct** ppStruct;         // +0
    bool* pValid;                 // +8
    BSFixedString* pQualified;    // +0x10
    LinkerProcessor** ppLinker;   // +0x18
    StructTypeInfo** ppTypeInfo;  // +0x20
};

// Q5: private stand-in; src: reasoned
struct ForEachFunctor
{
    ScrapSet* pSet;               // +0
    AddVarFunctor* pAddVar;       // +8
};

// Q5: private stand-in; src: reasoned
struct VarFunctor
{
    ObjStruct** ppStruct;         // +0
    AddVarFunctor* pAddVar;       // +8
    ScrapSet* pSet;               // +0x10
    LinkerProcessor** ppLinker;   // +0x18
    BSFixedString* pQualified;    // +0x20
};

// Q5: private stand-in; src: reasoned
struct lambda_686b088df364aa8385e73fa855effd8f
{
    int operator()(BSFixedString* asName, ObjStruct* apStruct);
    UnlinkedObject* pObject;      // +0
    LinkerProcessor* pLinker;     // +8
};

inline bool LookupStructType(ScatterTable* pTable, unsigned int hash, const BSFixedString& key, SmartPtr<StructTypeInfo>& sOut)
{
    ScatterEntry* pFound = nullptr;
    if (pTable->pEntries != nullptr)
    {
        ScatterEntry* pEntry = &pTable->pEntries[hash & (pTable->uiCapacity - 1)];
        if (pEntry != nullptr && pEntry->pNext != nullptr)
        {
            do
            {
                if (pEntry->pKey == key.pData)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry != nullptr && pEntry != pTable->pTerminator);
        }
    }
    bool bFound = (pFound != nullptr);
    if (bFound)
    {
        sOut = pFound->pValue;
    }
    return bFound;
}

void FUN_141b10830(unsigned int* pOut, unsigned __int64 uiKey, unsigned int uiSeed);
void FUN_141b13830(void* pAllocator);
void* FUN_141b138a0(void* pAllocator, unsigned int uiSize);
void FUN_142700b40(void* pPolicy);
BSFixedString FUN_142710ba0(const char* pName1, const char* pName2);
void FUN_14271a4a0(StructTypeInfo* pTypeInfo, unsigned int uiSize);
const StructOrderInfo* FUN_14279c460(const UnlinkedObject* pObject, const BSFixedString* pName);
int FUN_14279ebe0(VarFunctor* pFunctor, const ObjVariable* pVariable);
void FUN_1427a0e20(void* pTable, ForEachFunctor* pFunctor);

// <lambda_686b088df364aa8385e73fa855effd8f>::operator()  // src: PC_PDB_2019 0x14279e660
int lambda_686b088df364aa8385e73fa855effd8f::operator()(BSFixedString* asName, ObjStruct* apStruct)
{
    if (apStruct)
    {
        const char* pStructName = asName->QString();
        const char* pObjectName = this->pObject->sName.QString();
        BSFixedString sfullName = FUN_142710ba0(pObjectName, pStructName);

        SmartPtr<StructTypeInfo> pstructTypeInfo;
        unsigned int hash;
        ScatterTable* pTable = this->pLinker->pStructTypes;
        FUN_141b10830(&hash, (unsigned __int64)sfullName.pData, 0);

        if (LookupStructType(pTable, hash, sfullName, pstructTypeInfo) && pstructTypeInfo)
        {
            bool bstructValid = true;

            AddVarFunctor addVarFunctor;
            addVarFunctor.ppStruct = &apStruct;
            addVarFunctor.pValid = &bstructValid;
            addVarFunctor.pQualified = &sfullName;
            addVarFunctor.ppLinker = &this->pLinker;
            addVarFunctor.ppTypeInfo = &pstructTypeInfo.p;

            FUN_14271a4a0(pstructTypeInfo, apStruct->varTable.uiSize - apStruct->varTable.uiFree);

            const StructOrderInfo* pOrderInfo = FUN_14279c460(this->pObject, asName);
            ScrapSet alreadyHandledVars;
            FUN_141b13830(&alreadyHandledVars);
            alreadyHandledVars.uiCount = 0;
            alreadyHandledVars.uiFlags = 6;
            alreadyHandledVars.pAvailNodes = nullptr;
            alreadyHandledVars.pRoot = nullptr;
            ScrapNode* pNode = (ScrapNode*)FUN_141b138a0(&alreadyHandledVars, 0x80);
            pNode->uiUsedEntries = 0;
            pNode->pFirstNode = nullptr;
            alreadyHandledVars.pAvailNodes = pNode;

            if (pOrderInfo != nullptr)
            {
                VarFunctor varFunctor;
                varFunctor.ppStruct = &apStruct;
                varFunctor.pAddVar = &addVarFunctor;
                varFunctor.pSet = &alreadyHandledVars;
                varFunctor.ppLinker = &this->pLinker;
                varFunctor.pQualified = &sfullName;

                const ObjVariable* pVar = pOrderInfo->VarNamesA.begin();
                const ObjVariable* pEnd = pOrderInfo->VarNamesA.end();
                for (; pVar != pEnd; ++pVar)
                {
                    if (FUN_14279ebe0(&varFunctor, pVar) != 1)
                        break;
                }
            }

            VarTableSub* pVarTable = &apStruct->varTable;
            if (alreadyHandledVars.uiCount < pVarTable->uiSize - pVarTable->uiFree)
            {
                ForEachFunctor foreachFunctor;
                foreachFunctor.pSet = &alreadyHandledVars;
                foreachFunctor.pAddVar = &addVarFunctor;
                FUN_1427a0e20(pVarTable, &foreachFunctor);
            }

            pstructTypeInfo->iFlags = (bstructValid != false) + 2;

        }

    }
    return 1;
}

}   // namespace f4m_14279e660
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
