// src/f4staging/f4blk_140680000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140689110
namespace f4m_140689110 {
// src: PC_PDB_2019 (enum name)
enum SEX
{
    SEX_NONE = -1,   // src: reasoned name
    SEX_MALE = 0,    // src: reasoned name
    SEX_FEMALE = 1,  // src: reasoned name
    SEX_TOTAL = 2    // src: reasoned name
};

namespace BSResource {
    // src: PC_PDB_2019 (class name)
    struct ID {
        uint32_t file;  // src: modding community
        uint32_t ext;   // src: modding community
        uint32_t dir;   // src: modding community
    };
}

// src: PC_PDB_2019 0x1400431d0
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

namespace BSTextureDB {
    // src: PC_PDB_2019 0x141c96fb0
    bool GetDBID(const char* path, BSResource::ID& id);
}

namespace BSFaceGenUtils {
    const char* GetAsNearestDetailDDSFile(char* buffer, SEX sex, uint32_t age, const char* path);
}

// Builds the path of the face detail texture for a sex and age, falling back to the nearest lower age (in steps of
// ten years) that has a texture. Returns the buffer, or null when no texture exists.
// src: PC_PDB_2019 0x140689110
const char* BSFaceGenUtils::GetAsNearestDetailDDSFile(char* buffer, SEX sex, uint32_t age, const char* path)
{
    const char* result = 0;
    BSResource::ID id = { 0, 0, 0 };
    char sexChar = 'M';
    if (path && age <= 100 && sex < SEX_TOTAL && sex != SEX_NONE) {
        char baseName[260];
        strcpy_s(baseName, sizeof(baseName), path);
        char* extension = strrchr(baseName, '.');
        if (extension) {
            *extension = '\0';
            if (sex == SEX_FEMALE) {
                sexChar = 'F';
            }
            FormatTextBuffer(buffer, 260, "Textures\\%s%c%u.dds", baseName, sexChar, age);
            if (BSTextureDB::GetDBID(buffer, id)) {
                return buffer;
            }
            uint32_t nearestAge = age / 10 * 10;
            do {
                FormatTextBuffer(buffer, 260, "Textures\\%s%c%u.dds", baseName, sexChar, nearestAge);
                if (BSTextureDB::GetDBID(buffer, id)) {
                    result = buffer;
                }
                nearestAge -= 10;
            } while (!result && nearestAge);
        }
    }
    return result;
}
}   // namespace f4m_140689110

// @f4 0x140689380
namespace f4m_140689380 {
namespace BGSCharacterTint {
struct Entry;
}

struct TintEntry {
    uint8_t data[1];
};

struct TintEntryArray {
    TintEntry** data;
    uint32_t capacity;
    uint8_t pad0c[4];
    uint32_t size;
    uint8_t pad14[4];
};

struct AllocatorFunctorVtable;
struct HeapAllocatorFunctorVtable;

extern AllocatorFunctorVtable DAT_142c496c8;
extern HeapAllocatorFunctorVtable DAT_142c4a948;

extern "C" TintEntry* FUN_1402a54c0(TintEntry* entry);
extern "C" uint32_t FUN_141b10d80(BSTArrayBase* array, void* functor, uint32_t capacity, int64_t elementSize);

struct BSFaceGenUtils {
    static void DuplicateFaceTintData(TintEntryArray const& arOriginal, TintEntryArray& arDuplicate);
};

// src: PC_PDB_2019 0x140689380
void BSFaceGenUtils::DuplicateFaceTintData(TintEntryArray const& arOriginal, TintEntryArray& arDuplicate)
{
    uint32_t index = 0;
    if (arOriginal.size <= index)
        return;

    void* baseFunctor = &DAT_142c496c8;
    void* heapFunctor = &DAT_142c4a948;

    do
    {
        TintEntry* source = arOriginal.data[index];
        TintEntry* cloned = FUN_1402a54c0(source);

        void* functor[2];
        functor[0] = heapFunctor;
        functor[1] = &arDuplicate;
        auto t1 = arDuplicate.capacity;
        uint32_t added = FUN_141b10d80((BSTArrayBase*)((int8_t*)&arDuplicate + 0x10), functor, t1, 8);
        functor[0] = baseFunctor;

        if (0xFFFFFFFF != added)
        {
            uint32_t slotIndex;
            slotIndex = added;
            TintEntry** data;
            data = arDuplicate.data;
            TintEntry** slot = slotIndex + data;
            if (slot)
                *slot = cloned;
        }

        ++index;
    } while (index < (&arOriginal.size)[0]);
}
}   // namespace f4m_140689380

// @f4 0x140689440
namespace f4m_140689440 {
namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x140689440
void GenerateMipmapLevels(unsigned char *apucPixelBuffer, unsigned int auiDimensions,
                          unsigned int auiMipmapLevels) {
  unsigned char *destination = apucPixelBuffer + 4 * auiDimensions * auiDimensions;
  unsigned char *source = apucPixelBuffer;
  for (unsigned int level = 0; level < auiMipmapLevels; ++level) {
    unsigned char *levelSource = source;
    unsigned char *levelDestination = destination;
    const unsigned int previousWidth = auiDimensions;
    auiDimensions >>= 1;
    const unsigned int stride = previousWidth * 4;
    if (previousWidth == 1) {
      const unsigned char *pair = levelSource;
      *levelDestination++ =
          static_cast<unsigned char>((levelSource[0] + pair[4]) / 2u);
      *levelDestination++ =
          static_cast<unsigned char>((levelSource[1] + pair[5]) / 2u);
      *levelDestination++ =
          static_cast<unsigned char>((levelSource[2] + pair[6]) / 2u);
      *levelDestination++ =
          static_cast<unsigned char>((levelSource[3] + pair[7]) / 2u);
      levelSource += 8;
    } else {
      for (unsigned int y = 0; y < auiDimensions; ++y) {
        for (unsigned int x = 0; x < auiDimensions; ++x) {
          *levelDestination++ = static_cast<unsigned char>(
              (levelSource[0] + levelSource[4] + levelSource[stride] +
               levelSource[stride + 4]) /
              4u);
          *levelDestination++ = static_cast<unsigned char>(
              (levelSource[1] + levelSource[5] + levelSource[stride + 1] +
               levelSource[stride + 5]) /
              4u);
          *levelDestination++ = static_cast<unsigned char>(
              (levelSource[2] + levelSource[6] + levelSource[stride + 2] +
               levelSource[stride + 6]) /
              4u);
          *levelDestination++ = static_cast<unsigned char>(
              (levelSource[3] + levelSource[7] + levelSource[stride + 3] +
               levelSource[stride + 7]) /
              4u);
          levelSource += 8;
        }
        levelSource += stride;
      }
    }
    source = levelSource;
    destination = levelDestination;
  }
}
}
}   // namespace f4m_140689440

// @f4 0x1406896f0
namespace f4m_1406896f0 {
// Reasoned: FUN_140692630 with a true flag passed by address.
struct FUN_1406896f0_Object
{
    void* FUN_140692630(const bool* flag);
    void* FUN_1406896f0();
};

void* FUN_1406896f0_Object::FUN_1406896f0()
{
    bool flag = true;
    return FUN_140692630(&flag);
}
}   // namespace f4m_1406896f0

// @f4 0x140689ba0
namespace f4m_140689ba0 {
// Returns the fixed value 0x1400; what the value means is not known yet.
int FUN_140689ba0()
{
    return 0x1400;
}
}   // namespace f4m_140689ba0
