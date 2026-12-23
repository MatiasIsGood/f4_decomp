// src/f4staging/f4blk_140680000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x1406832e0
namespace f4m_1406832e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406832e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406832e0

// @f4 0x140683330
namespace f4m_140683330 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140683330(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140683330

// @f4 0x1406835c0
namespace f4m_1406835c0 {
struct BSFaceGenMorphDataHead;
struct Object2;
struct Object3;

struct BSFaceGenMorphDataHead
{
    void* m0;
    uint8_t pad8[0x80];
    void* pWrinkleWeightData;
    uint8_t DynamicMorphA;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    int m10;
};

extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142ceafc8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b11be0(void*);

void* FUN_1406835c0(BSFaceGenMorphDataHead* apThis)
{
    apThis->m0 = DAT_142ceafc8;
    if (apThis->pWrinkleWeightData != 0)
    {
        uint64_t index = 0;
        uint64_t count = 0x36;
        do
        {
            Object2* entry = (Object2*)(*(void**)((uint8_t*)apThis->pWrinkleWeightData + index));
            if (entry != 0)
            {
                void* block = entry->m8;
                if (DAT_1438cce00 != 2)
                {
                    void* savedBlock = block;
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    block = savedBlock;
                }
                FUN_141b0f2e0(DAT_1438cc980, block, 0);
                entry->m8 = 0;
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, entry, 0);
                *(void**)((uint8_t*)apThis->pWrinkleWeightData + index) = 0;
            }
            index += 8;
            --count;
        } while (count != 0);
        void* table = apThis->pWrinkleWeightData;
        if (DAT_1438cce00 != 2)
        {
            void* savedTable = apThis->pWrinkleWeightData;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            table = savedTable;
        }
        FUN_141b0f2e0(DAT_1438cc980, table, 0);
        apThis->pWrinkleWeightData = 0;
    }
    Object3* dyn = (Object3*)((uint8_t*)apThis + 0x90);
    void* data = (dyn->m0 & 0x80000000) != 0 ? (void*)((uint8_t*)dyn + 8) : dyn->m8;
    if (data != 0)
    {
        FUN_141b11be0(dyn);
        dyn->m10 = 0;
    }
    FUN_141b10fc0((uint8_t*)dyn + 0x10);
    apThis->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
    return DAT_142c4cc38;
}
}   // namespace f4m_1406835c0

// @f4 0x140683be0
namespace f4m_140683be0 {
// A 16-byte scratch handle the lookup fills in; its destructor drops the reference it holds.
struct FUN_140683be0_LookupScratch
{
    struct Counted
    {
        void* vtable;
        long refCount;  // 08
    };

    FUN_140683be0_LookupScratch();
    ~FUN_140683be0_LookupScratch();

    Counted* object;  // 00
    void* extra;      // 08
};

struct FUN_140683be0_MorphOwner;
struct FUN_140683be0_Morph;

FUN_140683be0_LookupScratch* FUN_141b16c20(FUN_140683be0_LookupScratch* scratch) throw();
void FUN_141b16ce0(FUN_140683be0_LookupScratch* scratch) throw();
FUN_140683be0_Morph* FUN_140684010(FUN_140683be0_MorphOwner* owner, FUN_140683be0_LookupScratch* scratch, const void* name) throw();
void FUN_140682580(int count, FUN_140683be0_Morph** morphs, float* values, void* target) throw();
void FUN_140682290(int count, FUN_140683be0_Morph** morphs, float* weights, float* values, void* target) throw();

inline FUN_140683be0_LookupScratch::FUN_140683be0_LookupScratch() { FUN_141b16c20(this); }
inline FUN_140683be0_LookupScratch::~FUN_140683be0_LookupScratch() { FUN_141b16ce0(this); }

bool FUN_140683be0(FUN_140683be0_MorphOwner* owner, const void* name, void* target, float value, bool absolute)
{
    bool applied = false;
    FUN_140683be0_LookupScratch scratch;
    FUN_140683be0_Morph* morph = FUN_140684010(owner, &scratch, name);
    if (morph)
    {
        if (absolute)
            FUN_140682580(1, &morph, &value, target);
        else
            FUN_140682290(1, &morph, 0, &value, target);
        applied = true;
    }
    return applied;
}
}   // namespace f4m_140683be0

// @f4 0x140683c90
namespace f4m_140683c90 {
class BSTriShape;
struct WrinkleWeightData;

namespace CompactingStore
{
    struct StoreBlock;

    // src: PC_PDB_2019 accessor symbols and stack layout
    class Accessor
    {
    public:
        // Q14: The accessor construction and destruction do not unwind.
        Accessor() throw();
        ~Accessor() throw();

        StoreBlock* pStoreBlock;
        void* pAddress;
    };
}

// src: PC_PDB_2019 morph symbols
struct FffTriMorphS
{
    const char* label;
    unsigned char cType;
};

struct FffTriDiffMorphS : FffTriMorphS
{
};

struct FffTriStatMorphS : FffTriMorphS
{
};

struct FffTriFileDataS
{
    // Q14: Reading a morph does not unwind the accessor.
    const FffTriDiffMorphS* GetDiffMorph(CompactingStore::Accessor& arAccess, unsigned int auiIndex) const throw();
    const FffTriStatMorphS* GetStatMorph(CompactingStore::Accessor& arAccess, unsigned int auiIndex) const throw();
};


// src: PC_PDB_2019 0x140682290
namespace BSFaceGenMorph
{
    // Q14: Applying morphs does not unwind the accessor.
    void ApplyMorphs(unsigned int auiNumMorphs, FffTriMorphS** apMorphs, WrinkleWeightData** apWrinkleWeights, float* apModifierValues, BSTriShape* apGeom) throw();
}

// src: RTTI and tri-file access
class BSFaceGenMorphData : public NiRefObject
{
public:
    const FffTriFileDataS& rTri;
};

// src: PC_PDB_2019 class layout
class BSFaceGenMorphDataHead : public BSFaceGenMorphData
{
public:
    enum
    {
        MORPH_MAPPING_SIZE = 108,
        MAX_MORPHS = MORPH_MAPPING_SIZE / 2,
        FIRST_STAT_MORPH = 0xB0,
        NO_MORPH = 0xFF,
    };

    void ApplyMorphs(unsigned int auiNumMorphs, unsigned int* apMorphIndices, float* apModifierValues, BSTriShape* apGeom);

    unsigned char MorphMapping[MORPH_MAPPING_SIZE];
    WrinkleWeightData** pWrinkleWeightData;
};


// src: PC_PDB_2019 0x140683c90
void BSFaceGenMorphDataHead::ApplyMorphs(unsigned int auiNumMorphs, unsigned int* apMorphIndices, float* apModifierValues, BSTriShape* apGeom)
{
    FffTriMorphS* morphsA[MAX_MORPHS];
    float morphvaluesA[MAX_MORPHS];
    FffTriMorphS** pMorph = morphsA;
    float* pValue = morphvaluesA;
    MemoryManager::AutoScrapBuffer wbuffer(auiNumMorphs * sizeof(WrinkleWeightData*), sizeof(WrinkleWeightData*));
    WrinkleWeightData** pWrinkleWeights = static_cast<WrinkleWeightData**>(wbuffer.pPtr);
    WrinkleWeightData** pWrinkle = pWrinkleWeights;
    CompactingStore::Accessor maccess;

    for (unsigned int i = 0; i < auiNumMorphs; ++i)
    {
        unsigned char ucMorph = static_cast<unsigned char>(apMorphIndices[i]);
        const FffTriMorphS* pFound = 0;
        for (unsigned int j = 0; j < MORPH_MAPPING_SIZE; j += 2)
        {
            if (pFound)
                break;
            if (MorphMapping[j] == ucMorph)
            {
                unsigned int uiIndex = MorphMapping[j + 1];
                const FffTriMorphS* mappedMorph = 0;
                if (uiIndex < FIRST_STAT_MORPH)
                    mappedMorph = rTri.GetDiffMorph(maccess, uiIndex);
                else if (uiIndex < NO_MORPH)
                    mappedMorph = rTri.GetStatMorph(maccess, uiIndex - FIRST_STAT_MORPH);
                pFound = mappedMorph;
            }
        }
        if (pFound)
        {
            *pMorph++ = const_cast<FffTriMorphS*>(pFound);
            *pValue++ = apModifierValues[i];
        }
        if (pWrinkleWeightData && pWrinkleWeightData[apMorphIndices[i]])
            *pWrinkle++ = pWrinkleWeightData[apMorphIndices[i]];
        else
            *pWrinkle++ = 0;
    }

    unsigned int uiNumFound = static_cast<unsigned int>(pMorph - morphsA);
    if (uiNumFound)
        BSFaceGenMorph::ApplyMorphs(uiNumFound, morphsA, pWrinkleWeights, morphvaluesA, apGeom);
}
}   // namespace f4m_140683c90

// @f4 0x140683e40
namespace f4m_140683e40 {
class BSFaceGenMorphData
{
public:
    virtual ~BSFaceGenMorphData();

    uint64_t unk08;
    uint64_t unk10;
};

struct WrinkleWeightData;

template<class T, unsigned N>
class BSTSmallArray
{
public:
    uint32_t unk00;
    uint32_t unk04;
    T*       unk08;
    uint64_t unk10;
};

class BSFaceGenMorphDataHead : public BSFaceGenMorphData
{
public:
    bool MorphExists(unsigned char aeIndex) const;

    unsigned char                MorphMapping[108];
    WrinkleWeightData**          pWrinkleWeightData;
    BSTSmallArray<unsigned char, 4> DynamicMorphA;
};

// MorphMapping holds (morph, slot) pairs; the morph is the even byte.
// src: PC_PDB_2019 0x140683e40
bool BSFaceGenMorphDataHead::MorphExists(unsigned char aeIndex) const
{
    bool bFound = false;
    for (unsigned int i = 0; i < sizeof(MorphMapping) / 2; ++i)
    {
        if (bFound)
        {
            break;
        }
        bFound = MorphMapping[i * 2] == aeIndex;
    }
    return bFound;
}
}   // namespace f4m_140683e40

// @f4 0x140683ec0
namespace f4m_140683ec0 {
// src: reasoned (a scoped lock on the shared table)
struct TableLock_140683ec0
{
    uint8_t data[0x10];
};

void        FUN_141b16c20(TableLock_140683ec0* lock) throw(); // locks
void        FUN_141b16ce0(TableLock_140683ec0* lock) throw(); // unlocks
const void* FUN_1429347a0(void* table, TableLock_140683ec0* lock, uint32_t index) throw(); // the name at the index
void*       FUN_140036a00(void* list) throw();                                            // adds an empty slot
void        FUN_141b41d70(void* dest, const void* source) throw();                        // copies a name

// src: reasoned (the name table: count at 0x10)
struct NameTable_140683ec0
{
    uint8_t  unk00[0x10];
    uint32_t count; // 0x10
};

// src: reasoned
struct Owner_140683ec0
{
    void FUN_140683ec0(void* list);

    uint8_t              unk00[0x10];
    NameTable_140683ec0* table; // 0x10
};

// Copies up to 176 names from the table into the list, under the table lock.
void Owner_140683ec0::FUN_140683ec0(void* list)
{
    TableLock_140683ec0 lock;
    FUN_141b16c20(&lock);
    uint32_t count = table->count;
    if (count > 0xB0)
        count = 0xB0;
    for (uint32_t i = 0; i < count; ++i)
    {
        const void* name = FUN_1429347a0(table, &lock, i);
        if (name)
        {
            void* slot = FUN_140036a00(list);
            if (slot)
                FUN_141b41d70(slot, name);
        }
    }
    FUN_141b16ce0(&lock);
}
}   // namespace f4m_140683ec0

// @f4 0x140683f70
namespace f4m_140683f70 {
void* FUN_1429347a0(void* arrays, void* context, uint32_t index);
void* FUN_142934a70(void* arrays, void* context, uint32_t index);

struct LookupOwner {
    uint64_t reserved0;
    uint64_t reserved8;
    void* records;
    uint8_t mapping[0x6c];

    // src: reasoned name -- scans the byte-key mapping and resolves a record from one of the two arrays.
    void* FindRecord(void* context, uint8_t key);
};

void* LookupOwner::FindRecord(void* context, uint8_t key)
{
    void* found = nullptr;
    for (uint32_t i = 0; i < 0x6c; i += 2) {
        if (found)
            break;
        if (mapping[i] == key) {
            uint32_t slot = mapping[i + 1];
            void* match = nullptr;
            if (slot < 0xb0)
                match = FUN_1429347a0(records, context, slot);
            else if (slot < 0xff)
                match = FUN_142934a70(records, context, slot - 0xb0);
            found = match;
        }
    }
    return found;
}
}   // namespace f4m_140683f70
