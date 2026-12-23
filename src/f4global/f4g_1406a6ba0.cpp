#include "f4_common.h"
#include "BSTArray.h"

class ScrapHeap;

// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

    friend void* operator new[](size_t auiSize, MemoryManager& arManager);
    friend void operator delete[](void* apMemory, MemoryManager& arManager);
};

// The engine heap and its initialization state.
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* operator new[](size_t auiSize, MemoryManager& arManager)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&arManager), &DAT_1438cce00);
    }
    return arManager.Allocate(auiSize, 0, false);
}

inline void operator delete[](void* apMemory, MemoryManager& arManager)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&arManager), &DAT_1438cce00);
    }
    arManager.Deallocate(apMemory, false);
}

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1406a6ba0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, InitialReserve and destructor.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown1406a6ba0Functor& functor, uint32_t count, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* base) throw();

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t auiReserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(this);
        Unknown1406a6ba0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    T* GetData() { return static_cast<T*>(pBuffer); }
};

// src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* pString;
};

// A record field's type.  src: PC_PDB_2019 CHUNK_ID
enum CHUNK_ID {
    CHUNK_ANAM = 0x4d414e41,
    CHUNK_UNAM = 0x4d414e55,
    CHUNK_XNAM = 0x4d414e58
};

// A plugin file being read.  src: f4decomp_symbols.json (TESFile members)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(char* apData);
    bool GetChunkData(void* apData, uint32_t auiSize);
};

// The data of one package template parameter.  src: PC_PDB_2019 IPackageData
class IPackageData {
public:
    virtual ~IPackageData();
    virtual void Unk008();
    virtual void LoadData(TESFile* apFile);
};

// Creates a package data of one type.  src: PC_PDB_2019 IBSTCreator<IPackageData>
class IBSTCreator {
public:
    virtual void Unk000();
    virtual IPackageData* CreateObject() const;
};

// The creators of package data by type name.  src: PC_PDB_2019
// BSTFactoryManager<BSFixedString,IBSTCreator<IPackageData>,256,BSTSingletonImplicit> (Factories, a BSTStaticHashMap)
class Unknown1406a6ba0FactoryManager {
public:
    // One slot of the map: the name, its creator and the next slot of the chain.
    struct Entry {
        const char* key;
        const IBSTCreator* value;
        Entry* next;
    };

    // A position in the map, or nowhere.
    struct Iterator {
        explicit Iterator(Entry* apEntry) : entry(apEntry) {}

        Entry* entry;
    };

    Entry* GetBucket(uint32_t auiHash) { return &entries[auiHash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& arKey, const IBSTCreator*& arpValue)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(arKey.pString), 0);
        Entry* found = nullptr;
        if (entries) {
            Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            arpValue = it.entry->value;
        }
        return result;
    }

    IPackageData* Create(const BSFixedString& arKey)
    {
        IPackageData* pData = nullptr;
        const IBSTCreator* pCreator = nullptr;
        GetAt(arKey, pCreator);
        if (pCreator) {
            pData = pCreator->CreateObject();
        }
        return pData;
    }

    void* pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Entry* sentinel;
    Entry buffer[256];
    Entry* entries;
};

static_assert(sizeof(Unknown1406a6ba0FactoryManager) == 6184, "BSTFactoryManager");

// BSTSingletonImplicit<BSTFactoryManager<...> >::QInstance.  src: f4decomp_symbols.json
Unknown1406a6ba0FactoryManager& FUN_1406a90b0();

// The data of the parameters of a package.  src: PC_PDB_2019 BGSPackageDataList (layout)
class BGSPackageDataList {
public:
    void DeleteData();
    void Load(TESFile* apFile, uint32_t aiSize);

    IPackageData** pDataA;
    uint8_t* pUIDsA;
    uint16_t uiDataSize;
    uint8_t ucNextUID;
};

// Reads aiSize package data records and their IDs from the file.
// src: PC_PDB_2019 0x1406a6ba0
void BGSPackageDataList::Load(TESFile* apFile, uint32_t aiSize)
{
    ucNextUID = 0;
    BSScrapArray<IPackageData*> pscrapDataA(aiSize);
    for (uint32_t i = 0; i < aiSize; ++i) {
        if (apFile->GetTESChunk() == CHUNK_ANAM) {
            char ctypeName[260];
            apFile->GetChunkData(ctypeName);
            apFile->NextChunk();
            BSFixedString ctypeNameID(ctypeName);
            IPackageData* pData = FUN_1406a90b0().Create(ctypeNameID);
            if (pData) {
                pData->LoadData(apFile);
                Unknown1406a6ba0Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &pscrapDataA;
                uint32_t index = pscrapDataA.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), pscrapDataA.uiAllocSize, sizeof(IPackageData*));
                functor.vtable = DAT_142c496c8;
                if (index != 0xffffffff) {
                    IPackageData** slot = pscrapDataA.GetData() + index;
                    if (slot) {
                        *slot = pData;
                    }
                }
            }
        }
    }
    uint32_t uiCount = pscrapDataA.size;
    if (pDataA) {
        DeleteData();
    }
    if (uiCount) {
        pDataA = new (DAT_1438cc980) IPackageData*[uiCount];
        for (uint32_t i = 0; i < uiCount; ++i) {
            pDataA[i] = pscrapDataA.GetData()[i];
        }
        pUIDsA = new (DAT_1438cc980) uint8_t[uiCount];
        for (uint32_t i = 0; i < uiCount; ++i) {
            if (apFile->GetTESChunk() == CHUNK_UNAM) {
                uint8_t temp;
                apFile->GetChunkData(&temp, 1);
                pUIDsA[i] = temp;
                apFile->NextChunk();
            } else {
                pUIDsA[i] = static_cast<uint8_t>(i);
                ucNextUID = static_cast<uint8_t>(i + 1);
            }
        }
    }
    uiDataSize = static_cast<uint16_t>(uiCount);
    if (apFile->GetTESChunk() == CHUNK_XNAM) {
        apFile->GetChunkData(&ucNextUID, 1);
        apFile->NextChunk();
    }
}
