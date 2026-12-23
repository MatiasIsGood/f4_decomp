// src/f4staging/f4blk_140490000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSimpleList.h"

// @f4 0x1404972a0
namespace f4m_1404972a0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1404972a0 {
    uint8_t unk00[0x2c8];
    void* ptr2c8;
};

extern "C" void FUN_1404972a0(Cls_1404972a0* self)
{
    void* p = self->ptr2c8;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
    self->ptr2c8 = nullptr;
}
}   // namespace f4m_1404972a0

// @f4 0x140497300
namespace f4m_140497300 {
struct Obj {
    char m_pad_0x0[0x2c8];
    void* m_value;
};

bool FUN_140497300(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140497300

// @f4 0x140497a70
namespace f4m_140497a70 {
struct ReferenceCollection;
uint32_t FUN_1403e3500(const ReferenceCollection* collection);

struct RegistryEntry
{
    uint64_t key;
    ReferenceCollection* collection;
    RegistryEntry* next;
};

struct RegistryIterator
{
    RegistryEntry* current;
    RegistryEntry* end;

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < end)
        {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance()
    {
        do
        {
            ++current;
        } while (current < end && !current->next);
    }
};

struct RegistryTable
{
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    RegistryEntry* chainEnd;
    void* allocator;
    RegistryEntry* entries;

    RegistryIterator Begin() const
    {
        RegistryIterator iterator = {0, 0};
        if (entries)
        {
            iterator.current = entries;
            iterator.end = entries + capacity;
            iterator.SkipEmpty();
        }
        return iterator;
    }

    RegistryEntry* End() const
    {
        return entries ? entries + capacity : 0;
    }
};

struct ReferenceRegistry
{
    unsigned char registryPrefix[0x48];
    RegistryTable table;

    uint32_t FUN_140497a70() const;
};

uint32_t ReferenceRegistry::FUN_140497a70() const
{
    uint32_t total = 0;
    RegistryIterator iterator = table.Begin();
    RegistryEntry* end = table.End();
    for (; iterator.current != end; iterator.Advance())
    {
        if (iterator.current && iterator.current->collection)
            total += FUN_1403e3500(iterator.current->collection);
    }
    return total;
}
}   // namespace f4m_140497a70

// @f4 0x140497f90
namespace f4m_140497f90 {
class TESWorldSpace;

bool FUN_140497f90(const TESWorldSpace*)
{
    return true;
}
}   // namespace f4m_140497f90

// @f4 0x140497fa0
namespace f4m_140497fa0 {
bool FUN_1403bcf00(unsigned char character);

// Characters that need no translation are accepted directly; anything else goes to the mapping table.
bool FUN_140497fa0(void* unused, unsigned char character)
{
    (void)unused;
    if (character == '?')
        return true;
    if (character == 'M')
        return true;
    return FUN_1403bcf00(character);
}
}   // namespace f4m_140497fa0

// @f4 0x140497fc0
namespace f4m_140497fc0 {
bool IsCellChildFormType(unsigned char a_formType);

// True for form types 0x3F and 0x4D, else whatever IsCellChildFormType says.
bool FUN_140497fc0(unsigned char a_formType)
{
	if (a_formType == 0x3F)
		return true;
	if (a_formType == 0x4D)
		return true;
	return IsCellChildFormType(a_formType);
}
}   // namespace f4m_140497fc0

// @f4 0x140497fe0
namespace f4m_140497fe0 {
class TESRegionPoint
{
public:
    TESRegionPoint(float afX, float afY);

    float fX;
    float fY;
};

class TESRegionPointList
{
public:
    bool IsInsideRegion(const TESRegionPoint* apPoint) const;
};

class TESWorldSpace;

class TESRegion
{
public:
    bool IsBorderRegion() const { return ((iFormFlags >> 6) & 1) != 0; }
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    char pad00[0x10];
    uint32_t iFormFlags;
    char pad14[0x14];
    BSSimpleList<TESRegionPointList*>* pPointLists;
    TESWorldSpace* pWorldSpace;
};

class TESRegionList : public BSSimpleList<TESRegion*>
{
public:
    virtual ~TESRegionList();
};

class TESDataHandler
{
public:
    char pad000[0xf50];
    TESRegionList* pRegionList;
};

// TESDataHandler::pinstanceS
extern TESDataHandler* DAT_1458cf080;

class TESWorldSpace
{
public:
    bool IsPointInBorderRegion(const NiPoint3& arPoint);

    char pad000[0x88];
    uint8_t cFlags;
};

// src: PC_PDB_2019 0x140497fe0
bool TESWorldSpace::IsPointInBorderRegion(const NiPoint3& arPoint)
{
    if ((cFlags & 4) == 0)
        return true;

    TESRegionPoint regionPoint(arPoint.x, arPoint.y);
    bool bInside = false;
    for (TESRegionList* pIter = DAT_1458cf080->pRegionList; pIter;
         pIter = static_cast<TESRegionList*>(pIter->m_pkNext))
    {
        TESRegion* pRegion = pIter->m_item;
        if (!pRegion)
            break;
        if (pRegion->IsBorderRegion() && !pRegion->IsDeleted() && pRegion->pWorldSpace == this)
        {
            for (BSSimpleList<TESRegionPointList*>* pNode = pRegion->pPointLists; pNode; pNode = pNode->m_pkNext)
            {
                TESRegionPointList* pList = pNode->m_item;
                if (!pList)
                    break;
                if (pList->IsInsideRegion(&regionPoint))
                    bInside = true;
            }
        }
    }
    return bInside;
}
}   // namespace f4m_140497fe0
