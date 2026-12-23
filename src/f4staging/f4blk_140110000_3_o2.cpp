// src/f4staging/f4blk_140110000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140113420
namespace f4m_140113420 {
struct Obj_140113420;

extern float DAT_142c48d60;

void FUN_140113480(Obj_140113420* self, int a, int b, uint64_t c, uint8_t flag);

static inline int Cell(float v)
{
    int i = (int)v;
    float f = (float)i;
    if (!(v - f >= 0.0f))
        f -= DAT_142c48d60;
    return (int)f >> 12;
}

void FUN_140113420(Obj_140113420* self, float x, float y, uint64_t c, uint8_t flag)
{
    int cx = Cell(x);
    int cy = Cell(y);
    FUN_140113480(self, cx, cy, c, flag);
}
}   // namespace f4m_140113420

// @f4 0x140113480
namespace f4m_140113480 {
extern uint8_t DAT_142c4bb83[];
extern __declspec(thread) char DAT_146a8c6f9;
uint64_t FUN_140066950(uint64_t, uint32_t);
uint64_t FUN_140112a80(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t);

int64_t FUN_140113480(uint64_t argument1,int argument2,uint32_t argument3,int64_t argument4,char argument5)

{
  int64_t value1;
  if (argument4 != 0) {
    value1 = FUN_140066950((uint64_t)(argument4),(uint32_t)(argument2 << 0x10 | argument3 & 0xffff));
    if (value1 != 0) {
      return value1;
    }
    if ((DAT_146a8c6f9 == '\0') && (argument5 != '\0')) {
      value1 = FUN_140112a80((uint64_t)(argument1),(uint64_t)(DAT_142c4bb83),(uint32_t)(argument2),(uint32_t)(argument3),(uint64_t)(argument4));
      return value1;
    }
  }
  return 0;
}
}   // namespace f4m_140113480

// @f4 0x140113930
namespace f4m_140113930 {
class TESWorldSpace;

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    bool GetPersistentCell() const;
    void GetDataXandY(int& arX, int& arY) const;
};

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    TESObjectCELL* GetPersistentCell() const;
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return !size ? 0 : static_cast<T*>(Allocator::data); }
    T* end() const { return !size ? 0 : static_cast<T*>(Allocator::data) + size; }
};

extern TESWorldSpace* DAT_1458d3050;

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    TESWorldSpace* GetWorldSpaceForCell(const TESObjectCELL* apCell);

    char pad000[0x758];
    BSTArray<TESWorldSpace*, BSTArrayHeapAllocator> kWorldSpaces;
};

// src: PC_PDB_2019 0x140113930
TESWorldSpace* TESDataHandler::GetWorldSpaceForCell(const TESObjectCELL* apCell)
{
    TESWorldSpace* pWorld = 0;
    if (DAT_1458d3050)
    {
        TESObjectCELL* pCell;
        if (apCell->GetPersistentCell())
        {
            pCell = DAT_1458d3050->GetPersistentCell();
        }
        else
        {
            int icellX;
            int icellY;
            apCell->GetDataXandY(icellX, icellY);
            pCell = DAT_1458d3050->GetCellFromKey((static_cast<short>(icellX) << 16) | static_cast<unsigned short>(icellY));
        }
        if (pCell == apCell)
            pWorld = DAT_1458d3050;
    }
    if (!pWorld)
    {
        for (TESWorldSpace** ppWorld = kWorldSpaces.begin(), **ppEnd = kWorldSpaces.end(); ppWorld != ppEnd; ++ppWorld)
        {
            TESWorldSpace* pCurrent = *ppWorld;
            if (pCurrent)
            {
                bool bPersistent = apCell->GetPersistentCell();
                DAT_1458d3050 = pCurrent;
                TESObjectCELL* pCell;
                if (bPersistent)
                {
                    pCell = pCurrent->GetPersistentCell();
                }
                else
                {
                    int icellX;
                    int icellY;
                    apCell->GetDataXandY(icellX, icellY);
                    pCell = pCurrent->GetCellFromKey((static_cast<short>(icellX) << 16) | static_cast<unsigned short>(icellY));
                }
                if (pCell == apCell)
                {
                    pWorld = pCurrent;
                    break;
                }
            }
        }
    }
    return pWorld;
}
}   // namespace f4m_140113930

// @f4 0x140113a60
namespace f4m_140113a60 {
// The thread heap flag (TLS offset 0x9c0) and the cache-state byte (0x6f9).  src: reasoned name
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;
extern "C" __declspec(thread) uint8_t DAT_146a8c6f9;

extern "C" void* FUN_140066950(void* object, uint32_t packed);
extern "C" void* FUN_140112a80(void* self, const char* empty, int32_t first, int32_t second,
                              void* object);
extern "C" void FUN_140113b30(void* self, void* result);

// The owner passed to the lookup and the final call.  src: reasoned name
struct LookupOwner
{
    uint8_t m_auGap00[0x10];
    void* m_pField10;  // 0x10
};

// Saves and restores the thread heap flag.  src: reasoned name
struct ThreadFlagGuard
{
    int32_t m_uSaved;

    explicit ThreadFlagGuard(int32_t value) throw() : m_uSaved(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = value;
    }
    ~ThreadFlagGuard() throw() { DAT_146a8c9c0 = m_uSaved; }
};

// src: reasoned name — resolves or builds the entry for the packed key pair.
void FUN_140113a60(LookupOwner* self, int16_t first, int16_t second, void* object)
{
    ThreadFlagGuard flag(0x67);

    int32_t secondValue = second;
    int32_t firstValue = first;

    void* result;
    if (object)
    {
        result = FUN_140066950(object, ((uint32_t)firstValue << 16) | (uint16_t)secondValue);
        if (!result)
        {
            if (DAT_146a8c6f9 != 0)
                result = NULL;
            else
                result = FUN_140112a80(self, "", firstValue, secondValue, object);
        }
    }
    else
    {
        result = NULL;
    }

    FUN_140113b30(self, result);
}
}   // namespace f4m_140113a60
