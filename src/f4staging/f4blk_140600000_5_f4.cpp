// src/f4staging/f4blk_140600000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1406054f0
namespace f4m_1406054f0 {
enum SEX { Male, Female, SexCount };

namespace Json {
enum ValueType { nullValue };

class Value {
public:
    Value(ValueType type);
    ~Value();
    unsigned size() const;
    Value& operator[](unsigned index);
    const Value& operator[](const char* key) const;
    const char* asCString() const;
    float asFloat() const;

private:
    uint64_t value_;
    unsigned type_;
    void* comments_;
    size_t start_;
    size_t limit_;
};
}

class BSFixedString {
public:
    BSFixedString(const char* apText);
    BSFixedString(const BSFixedString& arRhs);
    ~BSFixedString();

    const char* pData;
};

class MemoryManager {
public:
    void* Allocate(size_t auiSize, unsigned auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned* apFence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSCRC32 {
    void GenerateCRC(unsigned& arCRC, uint64_t auiData, unsigned auiSeed);
}

bool ReadJSONFile(const char* apFilename, Json::Value& arRoot);
int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);
const char* GetBodyMorphName(int aiRegion);

extern "C" {
extern const char* DAT_1437152b0[];
extern const char DAT_142cbca60[], DAT_142c7b700[], DAT_142c7b708[], DAT_142c7b714[], DAT_142c7b710[];
extern unsigned DAT_143716088, DAT_14371608c;
void FUN_140610270(void* apTable);
}

struct BoneBaseScales {
    struct Point3 {
        float x, y, z;
    };
    Point3 Scales[3];
};

template <class T>
struct StringMapEntry {
    StringMapEntry(const BSFixedString& arKey, T aValue, StringMapEntry* apNext) : Key(arKey), Value(aValue), pNext(apNext) {}

    BSFixedString Key;
    T Value;
    StringMapEntry* pNext;
};

template <class T>
struct StringTable {
    typedef StringMapEntry<T> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned auiHash, const BSFixedString& arKey) const
    {
        const Entry* result = 0;
        if (apTable) {
            const Entry* entry = &apTable[auiHash & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key.pData == arKey.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    __forceinline bool Insert(Entry* apTable, unsigned auiHash, const BSFixedString& arKey, T aValue)
    {
        if (!apTable)
            return false;
        unsigned mask = uiSize - 1;
        Entry* entry = &apTable[auiHash & mask];
        if (!entry->pNext) {
            new (entry) Entry(arKey, aValue, pTerminator);
            --uiFree;
            return true;
        }
        Entry* current = entry;
        do {
            if (current->Key.pData == arKey.pData) {
                current->Value = aValue;
                return true;
            }
            current = current->pNext;
        } while (current != pTerminator);
        unsigned freeCount = uiFree;
        Entry* freeEntry = 0;
        if (!freeCount)
            return false;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext)
                freeEntry = &apTable[uiLastFree];
        } while (!freeEntry);
        uiFree = freeCount - 1;

        unsigned hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)entry->Key.pData, 0);
        Entry* home = &apTable[hash & (uiSize - 1)];
        if (entry == home) {
            new (freeEntry) Entry(arKey, aValue, entry->pNext);
            entry->pNext = freeEntry;
        } else {
            while (home->pNext != entry)
                home = home->pNext;
            memcpy_s(freeEntry, sizeof(Entry), entry, sizeof(Entry));
            home->pNext = freeEntry;
            new (entry) Entry(arKey, aValue, pTerminator);
        }
        return true;
    }

    unsigned uiPad;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
    void* pAllocator;
    Entry* pTable;
};

template <class T, unsigned* SENTINEL>
struct StringMap : StringTable<T> {
    typedef StringTable<T> Table;

    static unsigned CalculateHash(const BSFixedString& arKey)
    {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.pData, 0);
        return hash;
    }

    StringMap()
    {
        this->uiSize = 0;
        this->uiFree = 0;
        this->uiLastFree = 0;
        this->pTerminator = reinterpret_cast<typename Table::Entry*>(SENTINEL);
        this->pTable = 0;
    }

    __forceinline bool GetAt(const BSFixedString& arKey, T& arValue) const
    {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.pData, 0);
        const typename Table::Entry* entry = Table::GetAt(this->pTable, hash, arKey);
        bool found = entry != 0;
        if (found)
            arValue = entry->Value;
        return found;
    }
    __forceinline void SetAt(const BSFixedString& arKey, T aValue)
    {
        unsigned hash = CalculateHash(arKey);
        while (!this->Insert(this->pTable, hash, arKey, aValue))
            FUN_140610270(static_cast<Table*>(this));
    }
    bool Empty() const { return this->uiSize - this->uiFree == 0; }
};

struct HashMapHeader {
    uint64_t uiPad;
};

template <class T, unsigned* SENTINEL>
struct HashMap : HashMapHeader, StringMap<T, SENTINEL> {
};

class TESRace {
public:
    struct BodyMorphData {
        ~BodyMorphData();

        HashMap<BoneBaseScales*, &DAT_143716088> BoneBaseScalesMap;
        HashMap<void*, &DAT_14371608c> BoneModifiersMap;
    };

    struct ClearMapFunctor {
        TESRace* pRace;
        SEX* peSex;
    };

    virtual void VirtualSlots00();
    virtual void VirtualSlots01();
    virtual void VirtualSlots02();
    virtual void VirtualSlots03();
    virtual void VirtualSlots04();
    virtual void VirtualSlots05();
    virtual void VirtualSlots06();
    virtual void VirtualSlots07();
    virtual void VirtualSlots08();
    virtual void VirtualSlots09();
    virtual void VirtualSlots10();
    virtual void VirtualSlots11();
    virtual void VirtualSlots12();
    virtual void VirtualSlots13();
    virtual void VirtualSlots14();
    virtual void VirtualSlots15();
    virtual void VirtualSlots16();
    virtual void VirtualSlots17();
    virtual void VirtualSlots18();
    virtual void VirtualSlots19();
    virtual void VirtualSlots20();
    virtual void VirtualSlots21();
    virtual void VirtualSlots22();
    virtual void VirtualSlots23();
    virtual void VirtualSlots24();
    virtual void VirtualSlots25();
    virtual void VirtualSlots26();
    virtual void VirtualSlots27();
    virtual void VirtualSlots28();
    virtual void VirtualSlots29();
    virtual void VirtualSlots30();
    virtual void VirtualSlots31();
    virtual void VirtualSlots32();
    virtual void VirtualSlots33();
    virtual void VirtualSlots34();
    virtual void VirtualSlots35();
    virtual void VirtualSlots36();
    virtual void VirtualSlots37();
    virtual void VirtualSlots38();
    virtual void VirtualSlots39();
    virtual void VirtualSlots40();
    virtual void VirtualSlots41();
    virtual void VirtualSlots42();
    virtual void VirtualSlots43();
    virtual void VirtualSlots44();
    virtual void VirtualSlots45();
    virtual void VirtualSlots46();
    virtual void VirtualSlots47();
    virtual void VirtualSlots48();
    virtual void VirtualSlots49();
    virtual void VirtualSlots50();
    virtual void VirtualSlots51();
    virtual void VirtualSlots52();
    virtual void VirtualSlots53();
    virtual void VirtualSlots54();
    virtual void VirtualSlots55();
    virtual void VirtualSlots56();
    virtual void VirtualSlots57();
    virtual const char* GetFormEditorID() const;

    void GetBodyMorphBoneBaseScalesFilename(SEX aeSex, int aeComponent, char* apBuffer, size_t auiBufferSize) const
    {
        FormatTextBuffer(apBuffer, auiBufferSize, DAT_142cbca60, GetFormEditorID(), DAT_1437152b0[aeSex], GetBodyMorphName(aeComponent));
    }
    bool ImportBodyMorphBoneBaseScales(SEX aeSex, bool aClearIfNotFound);

    unsigned char OtherFormData[0x6a0];
    BodyMorphData* pBodyMorphData[SexCount];
};

extern "C" void FUN_140608540(TESRace::ClearMapFunctor* apFunctor);

// src: PC_PDB_2019 0x1406054f0
bool TESRace::ImportBodyMorphBoneBaseScales(SEX aeSex, bool aClearIfNotFound)
{
    char cfile[260];
    ClearMapFunctor fnClearMap = { this, &aeSex };
    bool bCleared = aClearIfNotFound;
    if (bCleared)
        FUN_140608540(&fnClearMap);

    bool bImported = false;
    for (unsigned region = 0; region < 3; ++region) {
        GetBodyMorphBoneBaseScalesFilename(aeSex, region, cfile, sizeof(cfile));
        Json::Value kdata(Json::nullValue);
        if (ReadJSONFile(cfile, kdata)) {
            if (!bCleared) {
                FUN_140608540(&fnClearMap);
                bCleared = true;
            }
            if (!pBodyMorphData[aeSex]) {
                void* memory = MemoryManager::GetSingleton().Allocate(sizeof(BodyMorphData), 0, false);
                pBodyMorphData[aeSex] = memory ? new (memory) BodyMorphData : 0;
            }
            for (unsigned bone = 0; bone < kdata.size(); ++bone) {
                const Json::Value& kentry = kdata[bone];
                BSFixedString cbone(kentry[DAT_142c7b700].asCString());
                BoneBaseScales* pScales;
                if (!pBodyMorphData[aeSex]->BoneBaseScalesMap.GetAt(cbone, pScales)) {

                    pScales = static_cast<BoneBaseScales*>(MemoryManager::GetSingleton().Allocate(sizeof(BoneBaseScales), 0, false));
                    pBodyMorphData[aeSex]->BoneBaseScalesMap.SetAt(cbone, pScales);
                }
                const Json::Value& kscale = kentry[DAT_142c7b708];
                pScales->Scales[region].x = 1.0f;
                pScales->Scales[region].y = kscale[DAT_142c7b714].asFloat();
                pScales->Scales[region].z = kscale[DAT_142c7b710].asFloat();
            }
            bImported = true;
        } else {
            BodyMorphData* pData = pBodyMorphData[aeSex];
            if (pData && pData->BoneModifiersMap.Empty() && pData->BoneBaseScalesMap.Empty()) {
                pData->~BodyMorphData();
                MemoryManager::GetSingleton().Deallocate(pData, false);
                pBodyMorphData[aeSex] = 0;
            }
        }
    }
    return bImported;
}
}   // namespace f4m_1406054f0
