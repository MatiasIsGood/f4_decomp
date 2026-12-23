// src/f4staging/f4blk_140270000_a_o2_mhkmasktocmpfdat142c68030.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142c68030
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "NiPoint3.h"
#include <stdio.h>
#include <type_traits>
extern "C" { extern __declspec(align(16)) const int DAT_142c68030[16 * 4]; }

// @f4 0x14027a120
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14027a120 {
// This unit's float mask table (the prelude's HK_MASKTOCMP_F hook). Q14: declared 16-byte aligned, in the prelude's own
// extern "C" form, so its rows load with movaps as in the game.
#define HK_MASKTOCMP_F DAT_142c68030


// src: reasoned layout of the integer-space conversion parameters
class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
};

// src: symbol names and reasoned partial layouts
class hknpWorld
{
    std::aligned_storage<0x180, 16>::type worldState;
public:
    hkIntSpaceUtil m_intSpaceUtil;
};

class bhkWorld
{
    std::aligned_storage<0x60, 8>::type worldState;
public:
    hknpWorld* world;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

// src: PC_PDB_2019 (TESObjectREFR::pParentCell at 0xb8)
class PlayerCharacter
{
    std::aligned_storage<0xb8, 8>::type refrState;
public:
    TESObjectCELL* pParentCell;
};

extern PlayerCharacter* DAT_145aa4388;   // the player singleton
extern const float DAT_1436de54c;   // fHk2BSScaleSC (Havok to game units)

namespace NVFlex
{
    // src: PC_PDB_2019 0x14027a120
    void printWorld(const hkAabb16& aabb16)
    {
        PlayerCharacter* player = DAT_145aa4388;
        if (player)
        {
            TESObjectCELL* cell = player->pParentCell;
            if (cell)
            {
                bhkWorld* havokWorld = cell->GetHavokWorld();
                if (havokWorld)
                {
                    const hknpWorld* world = havokWorld->world;
                    if (world)
                    {
                        const hkIntSpaceUtil& intSpace = world->m_intSpaceUtil;
                        // Q14: the U16->U32 head/tail conversions spelled with one shared zero made before the load
                        // (setConvertHead/TailU16ToU32 each make their own, which swaps two registers)
                        hkIntVector zero;
                        zero.setZero();
                        hkIntVector packedBounds;
                        packedBounds.load<4>(reinterpret_cast<const hkUint32*>(&aabb16));

                        hkAabb bounds;
                        hkIntVector minInts;
                        minInts.setCombineHead16To32(zero, packedBounds);
                        minInts.convertS32ToF32(bounds.m_min);
                        bounds.m_min.mul(intSpace.m_bitScaleInv);
                        bounds.m_min.sub(intSpace.m_bitOffsetLow);

                        hkIntVector maxInts;
                        maxInts.setCombineTail16To32(zero, packedBounds);
                        maxInts.convertS32ToF32(bounds.m_max);
                        bounds.m_max.mul(intSpace.m_bitScaleInv);
                        bounds.m_max.sub(intSpace.m_bitOffsetLow);

                        NiPoint3 min;
                        min.x = DAT_1436de54c * bounds.m_min.getComponent(0).getReal();
                        min.y = DAT_1436de54c * bounds.m_min.getComponent(1).getReal();
                        min.z = DAT_1436de54c * bounds.m_min.getComponent(2).getReal();

                        NiPoint3 max;
                        max.x = DAT_1436de54c * bounds.m_max.getComponent(0).getReal();
                        max.y = DAT_1436de54c * bounds.m_max.getComponent(1).getReal();
                        max.z = DAT_1436de54c * bounds.m_max.getComponent(2).getReal();

                        printf("[(%.3f, %.3f, %.3f), (%.3f, %.3f, %.3f)]",
                               min.x, min.y, min.z, max.x, max.y, max.z);
                        return;
                    }
                }
            }
        }

        printf("[NO WORLD!]");
    }
}
}   // namespace f4m_14027a120
#pragma pop_macro("HK_MASKTOCMP_F")
