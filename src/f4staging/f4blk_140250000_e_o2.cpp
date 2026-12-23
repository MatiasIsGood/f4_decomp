// src/f4staging/f4blk_140250000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// @f4 0x14025e450
namespace f4m_14025e450 {
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, unsigned *);
void FUN_141b10fc0(BSTArrayBase *);
void FUN_141b11250(BSTArrayHeapAllocator *);
struct FlexExtAsset;
extern "C" void flexExtDestroyAsset(FlexExtAsset *);

namespace NVFlex {
inline void Free(void *block) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  DAT_1438cc980.Deallocate(block, false);
}

template <class T> struct DebrisArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](size_t index) const { return static_cast<T *>(data)[index]; }
  void clear() {
    if (data) {
      T *item = static_cast<T *>(data);
      const unsigned count = size;
      for (unsigned i = 0; i < count; ++i, ++item)
        item->~T();
      Deallocate();
      size = 0;
    }
  }
  ~DebrisArray() {
    clear();
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
};
struct DebrisTemplate {
  void *geometry;
  FlexExtAsset *asset;
  ~DebrisTemplate() {
    if (asset)
      flexExtDestroyAsset(asset);
    if (geometry)
      Free(geometry);
  }
  static void operator delete(void *block) { Free(block); }
};
struct DebrisMesh {
  void *shape, *data;
  void *buffer;
};
struct DebrisGeometry {
  void *shape, *buffer;
};
extern DebrisArray<DebrisArray<DebrisTemplate *>> DAT_1458e10e8;
extern DebrisArray<DebrisMesh *> DAT_1458e1100;
extern DebrisArray<DebrisGeometry *> DAT_1458e1118;

// src: PC_PDB_2019 0x14025e450
void ShutdownDebris() {
  const unsigned groupCount = DAT_1458e10e8.size;
  for (unsigned group = 0; group < groupCount; ++group) {
    const unsigned templateCount = DAT_1458e10e8[group].size;
    for (unsigned i = 0; i < templateCount; ++i)
      delete DAT_1458e10e8[group][i];
  }
  for (unsigned i = 0; i < DAT_1458e1100.size; ++i)
    Free(DAT_1458e1100[i]->buffer);
  for (unsigned i = 0; i < DAT_1458e1118.size; ++i)
    Free(DAT_1458e1118[i]->buffer);
  DAT_1458e10e8.clear();
  DAT_1458e1100.clear();
  DAT_1458e1118.clear();
}
} // namespace NVFlex
}   // namespace f4m_14025e450

// @f4 0x14025e6c0
namespace f4m_14025e6c0 {
extern const char* FUN_140053f30(const char* text, const char* fragment);
extern const char* FUN_141b41fe0(const void* material);

int FUN_14025e6c0(const char* path, const void* material, const char* model)
{
    int type = 25;
    if (_strnicmp("Explosion", path, 9) == 0)
        return 16;

    if (_strnicmp("Effects\\ImpactBallistic", path, 23) == 0) {
        path += 23;
        if (_strnicmp("Dirt", path, 4) == 0) {
            type = 3;
        } else if (_strnicmp("Glass", path, 5) == 0) {
            type = 5;
            if (FUN_140053f30(model, "Egg"))
                type = 4;
            else if (FUN_140053f30(FUN_141b41fe0(material), "Ceramic"))
                type = 6;
        } else if (_strnicmp("Metal", path, 5) == 0) {
            type = 8;
        } else if (_strnicmp("Generic", path, 7) == 0) {
            if (FUN_140053f30(FUN_141b41fe0(material), "Plastic"))
                type = 10;
            else if (FUN_140053f30(FUN_141b41fe0(material), "Bone"))
                type = 0;
            else if (FUN_140053f30(FUN_141b41fe0(material), "cloth"))
                type = 1;
            else if (FUN_140053f30(FUN_141b41fe0(material), "Tire"))
                type = 14;
            else if (FUN_140053f30(FUN_141b41fe0(material), "Paper"))
                type = 9;
            else if (FUN_140053f30(FUN_141b41fe0(material), "wood"))
                type = 15;
            else if (FUN_140053f30(FUN_141b41fe0(material), "stone"))
                type = 11;
            else if (FUN_140053f30(FUN_141b41fe0(material), "concrete"))
                type = 13;
            else if (FUN_140053f30(FUN_141b41fe0(material), "brick"))
                type = 12;
            else if (FUN_140053f30(FUN_141b41fe0(material), "Ceramic"))
                type = 6;
            else if (FUN_140053f30(FUN_141b41fe0(material), "metal"))
                type = 8;
        } else if (_strnicmp("Stone", path, 5) == 0) {
            type = 11;
            if (FUN_140053f30(FUN_141b41fe0(material), "Brick"))
                type = 12;
            else if (FUN_140053f30(FUN_141b41fe0(material), "Concrete"))
                type = 13;
        } else if (_strnicmp("Wood", path, 4) == 0) {
            type = 15;
        }
    } else {
        printf("UNKNOWN NIF %s : %s\n", path, FUN_141b41fe0(material));
    }
    return type;
}
}   // namespace f4m_14025e6c0

// @f4 0x14025eca0
namespace f4m_14025eca0 {
// src: PC_PDB_2019 0x14025eca0
// Shared/NVFlex/Debris.cpp

namespace NVFlex
{

struct ExplosionTemplate
{
    float strengthMinScale;  // 0x00
    float strengthMaxScale;  // 0x04
    float biasScale;         // 0x08
    float radiusScale;       // 0x0c
    const char* weapon;      // 0x10
    int countMin;            // 0x18
    int countMax;            // 0x1c
    float lifetime;          // 0x20
};

extern "C"
{
    extern unsigned int DAT_1458e1110;
    extern ExplosionTemplate** DAT_1458e1100;
}

ExplosionTemplate* GetExplosion(const char* weaponName)
{
    unsigned int count = DAT_1458e1110;
    if (count == 0)
        return 0;

    if (!weaponName)
        return DAT_1458e1100[0];

    char strippedName[0x400];
    char* pDest = strippedName;
    while ((*pDest++ = *weaponName++) != 0)
        ;

    pDest = strippedName;
    const char* pSrc = strippedName;
    if (*pSrc != 0)
    {
        do
        {
            if (*pSrc == ',' || *pSrc == '=')
            {
                *pDest = ' ';
            }
            else if (!isspace((unsigned char)*pSrc))
            {
                *pDest = *pSrc;
            }
            else
            {
                ++pSrc;
                continue;
            }

            ++pSrc;
            ++pDest;
        } while (*pSrc != 0);
    }
    *pDest = 0;

    for (unsigned int i = 0; i < count; ++i)
    {
        if (_stricmp(DAT_1458e1100[i]->weapon, strippedName) == 0)
            return DAT_1458e1100[i];
    }

    return DAT_1458e1100[0];
}

} // namespace NVFlex
}   // namespace f4m_14025eca0

// @f4 0x14025edb0
namespace f4m_14025edb0 {
// src: PC_PDB_2019 0x14025edb0
// NVFlex::GetCreatureTemplate

namespace NVFlex {

enum DebrisType
{
    DT_None = 0
};

struct CreatureTemplate
{
    float strengthMinScale;     // 0x00
    float strengthMaxScale;     // 0x04
    char* creature;             // 0x08
    int countMin;               // 0x10
    int countMax;               // 0x14
    DebrisType debrisType;      // 0x18
    unsigned int formId;        // 0x1C
};

CreatureTemplate* GetCreatureTemplate(const char* creatureName);

} // namespace NVFlex

extern "C" __declspec(dllimport) int __cdecl isspace(int c);

// The creature templates the debris system knows about.
extern "C" int DAT_1458e1128;
extern "C" NVFlex::CreatureTemplate** DAT_1458e1118;

NVFlex::CreatureTemplate* NVFlex::GetCreatureTemplate(const char* creatureName)
{
    const unsigned int numTemplates = DAT_1458e1128;
    if (numTemplates == 0)
        return 0;
    if (!creatureName)
        return 0;

    char strippedName[0x400];
    strcpy(strippedName, creatureName);

    char* q = strippedName;
    char* p = strippedName;
    while (*p)
    {
        if (*p == ',' || *p == '=')
            *q = ' ';
        else if (!isspace(static_cast<unsigned char>(*p)))
            *q = *p;
        else
        {
            ++p;
            continue;
        }
        ++p;
        ++q;
    }
    *q = 0;

    for (unsigned int i = 0; i < numTemplates; ++i)
    {
        if (_stricmp(DAT_1458e1118[i]->creature, strippedName) == 0)
            return DAT_1458e1118[i];
    }
    return 0;
}
}   // namespace f4m_14025edb0
