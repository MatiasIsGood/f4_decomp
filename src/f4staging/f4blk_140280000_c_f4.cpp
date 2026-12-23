// src/f4staging/f4blk_140280000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14028cd30
namespace f4m_14028cd30 {
class BSFixedString;
class MemoryManager;
uint8_t * FUN_14028cd30(uint8_t *self,uint8_t *a1);
class BSFixedString {
public:
    char const * QString() const;
};
class MemoryManager {
    friend uint8_t * FUN_14028cd30(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_142c6a148;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint64_t FUN_140169080(uint8_t *);
uint8_t FUN_14028c4a0(uint8_t *, uint8_t *);

uint8_t * FUN_141b41e70(uint8_t *, char *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t * FUN_14028cd30(uint8_t *self,uint8_t *a1)
{
    int64_t v2;
    uint8_t *this_00;
    uint64_t v3;
    char *v4;

    FUN_14028c4a0((uint8_t *)self,(uint8_t *)a1);
    *(uint8_t ***)self = (uint8_t **)(&DAT_142c6a148);
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x10, 0, false)));
    v3 = 0;
    *(uint64_t *)(self + 0x10) = (this_00 != (uint8_t *)0x0 ? FUN_140169080(this_00) : v3);
    v4 = ((char *)(((BSFixedString *)((uint8_t *)(*(int64_t *)(a1 + 0x10) + 8)))->QString()));
    v2 = *(int64_t *)(self + 0x10);
    MemoryContextScope ctx0(0x62);
    FUN_141b41e70((uint8_t *)(v2 + 8),v4);
    return self;
}
}   // namespace f4m_14028cd30

// @f4 0x14028ce00
namespace f4m_14028ce00 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// A string kept once in the global string table.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    const char* QString() const;
    BSFixedString& operator=(const char* apString);
    void* pData;
};
// The base of the parts a form is built from.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A texture file name.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESTexture();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    BSFixedString textureName;
};

// One kind of data a region has (objects, weather, map, landscape, grass, sound).  src: PC_PDB_2019 (class name,
// field names); virtual function names src: reasoned
class TESRegionData {
public:
    // src: PC_PDB_2019 (bound name)
    TESRegionData(const TESRegionData& arData);
    virtual ~TESRegionData();
    virtual void Init();
    virtual void Clear();
    virtual unsigned int GetType() const = 0;
    bool bOverride;
    bool bIgnore;
    unsigned char cPriority;
};

// A region's landscape texture.  src: PC_PDB_2019 (class name, field name)
class TESRegionDataLandscape : public TESRegionData {
public:
    // src: PC_PDB_2019 (bound name)
    TESRegionDataLandscape(const TESRegionData& aData);
    TESTexture* pCanopyShadowTexture;
};

TESRegionDataLandscape::TESRegionDataLandscape(const TESRegionData& aData) : TESRegionData(aData)
{
    pCanopyShadowTexture = new TESTexture();
    if (aData.GetType() == 5) {
        const char* pName = static_cast<const TESRegionDataLandscape&>(aData).pCanopyShadowTexture->textureName.QString();
        TESTexture* pNew = pCanopyShadowTexture;
        MemoryContextScope context(0x62);
        pNew->textureName = pName;
    }
}
}   // namespace f4m_14028ce00
