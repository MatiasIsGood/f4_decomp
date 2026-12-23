#include "f4_common.h"

class BSFixedString
{
public:
    const char* pData;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class IPackageData;

template <class T>
struct IBSTCreator
{
public:
    virtual ~IBSTCreator();
    virtual T* CreateImpl() const;
};

template <class K, class V>
struct BSTHashMapEntry
{
    K key;
    V value;
    BSTHashMapEntry* pNext;
};

template <class K, class V, unsigned int N>
class BSTStaticHashMap
{
public:
    typedef BSTHashMapEntry<K, V> Entry;

    __forceinline Entry* Find(const K& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey.pData, 0);
        Entry* pResult = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == arKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    unsigned int pad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiCapacity;
    unsigned __int64 pad10;
    Entry* pSentinel;
    Entry kBuffer[N];
    Entry* pEntries;
};

template <class T>
class BSTSingletonImplicit
{
};

template <class K, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    static BSTFactoryManager& QInstance();

    BSTStaticHashMap<K, const Creator*, N> kFactories;
};

template <>
class BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> >
{
public:
    static BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, ::BSTSingletonImplicit>& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> PackageDataFactory_1406b26e0;

unsigned char* InitializeFields0And8And10And12(unsigned char* apList);

class BGSPackageDataList
{
public:
    BGSPackageDataList() { InitializeFields0And8And10And12(reinterpret_cast<unsigned char*>(this)); }
    ~BGSPackageDataList();
    unsigned char Add(IPackageData* apData, unsigned char aucIndex);
    void DeleteData();

    void* pData[3];
};

extern BSFixedString DAT_145a03030;

static __forceinline IPackageData* CreatePackageData_1406b26e0(const BSFixedString& arName)
{
    IPackageData* pData = 0;
    const PackageDataFactory_1406b26e0& rManager = BSTSingletonImplicit<PackageDataFactory_1406b26e0>::QInstance();
    BSTHashMapEntry<BSFixedString, const IBSTCreator<IPackageData>*>* pEntry = rManager.kFactories.Find(arName);
    if (pEntry)
    {
        const IBSTCreator<IPackageData>* pCreator = pEntry->value;
        if (pCreator)
            pData = pCreator->CreateImpl();
    }
    return pData;
}

// src: PC_PDB_2019 0x1406b26e0
void UnitTestBGSPackageDataTopic()
{
    BGSPackageDataList kList;
    kList.Add(CreatePackageData_1406b26e0(DAT_145a03030), 0xff);
    kList.DeleteData();
}
