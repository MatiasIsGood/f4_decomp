// src/f4staging/f4blk_140250000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <ctype.h>
#include "BSTArray.h"
#include <stdio.h>
#include <string.h>
#include <float.h>
#include <new>

// @f4 0x14025f930
namespace f4m_14025f930 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142937fa6(void*);

void FUN_14025f930(Object* apArg1)
{
    if (apArg1 != 0)
    {
        if (apArg1->m8 != 0)
        {
            FUN_142937fa6(apArg1->m8);
        }
        void* value3 = apArg1->m0;
        if (apArg1->m0 != 0)
        {
            void* value2 = apArg1->m0;
            if (DAT_1438cce00 != 2)
            {
                void* value = apArg1->m0;
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                value2 = value;
            }
            FUN_141b0f2e0(DAT_1438cc980, value2, 0);
            value3 = value2;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
}
}   // namespace f4m_14025f930

// @f4 0x14025f9d0
namespace f4m_14025f9d0 {
namespace NVFlex {

// src: PDB 1.10.155 - NVFlex::StripWhiteSpace (Debris.obj)
void StripWhiteSpace(char *s)
{
	char *dst = s;
	char *src = s;
	while (*src != 0)
	{
		unsigned char c = *src;
		if (c == ',' || c == '=')
		{
			*dst = ' ';
			++src;
			++dst;
		}
		else if (isspace(c) == 0)
		{
			*dst = *src;
			++src;
			++dst;
		}
		else
		{
			++src;
			continue;
		}
	}
	*dst = 0;
}

}
}   // namespace f4m_14025f9d0

// @f4 0x14025fa40
namespace f4m_14025fa40 {
extern const char DAT_142c4bf28[], DAT_142c67508[];
extern const void *DAT_142c4a948[], *DAT_142c496c8[];
struct HeapFunctor { const void *const *vtable; BSTArrayHeapAllocator *allocator; };

extern void *AllocateDefaultAlignedBytes(size_t);
namespace NVFlex {
enum DebrisType { UnknownDebris = 25 };
struct DebrisTemplate {
  void *geometry, *asset;
  float scale, frequency, normalVelocity, randomVelocity, lifetime;
};
struct CreatureDebris {
  float strengthMin, strengthMax;
  char *creatureName;
  int countMin, countMax;
  DebrisType matType;
  int formId;
  CreatureDebris() : creatureName(0) {}
  void *operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
};
struct WeaponDebris {
  float strengthMin, strengthMax, radius, bias;
  char *weapon;
  int countMin, countMax;
  void *form;
  WeaponDebris() : weapon(0) {}
  void *operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
};
template<class T> struct DebrisArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  void Append(const T &item) {
    unsigned index;
    {
      HeapFunctor functor = { DAT_142c4a948, this };
      index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
      functor.vtable = DAT_142c496c8;
    }
    if (index != ~0u) new(static_cast<T *>(data) + index) T(item);
  }
};
extern DebrisArray<DebrisArray<DebrisTemplate *> > DAT_1458e10e8;
extern DebrisArray<CreatureDebris *> DAT_1458e1118;
extern DebrisArray<WeaponDebris *> DAT_1458e1100;
DebrisTemplate *LoadDebris(const char *path, float scale, float particleSpacingScale);
DebrisType StringToDebrisType(const char *material);

// src: PC_PDB_2019 0x14025fa40
void LoadDebrisPrefs() {
  FILE *file = fopen("nvdebris.txt", DAT_142c4bf28);
  if (!file) return;
  while (!feof(file)) {
    char buf[2048], material[256], nif[256];
    fgets(buf, sizeof(buf), file);
    char *out = buf;
    char *ch = buf;
    while (*ch) {
      if (*ch == ',' || *ch == '=') {
        *out = ' ';
        ++ch;
        ++out;
      } else if (!isspace(static_cast<unsigned char>(*ch))) {
        *out = *ch;
        ++ch;
        ++out;
      } else {
        ++ch;
      }
    }
    *out = 0;
    if (!buf[0] || buf[0] == '#') continue;
    float scale, frequency, normalVelocity = 50.0f, randomVelocity = 1.0f, particleSpacingScale = 1.0f, lifetime = FLT_MAX;
    if (sscanf(buf, DAT_142c67508, material, nif, &scale, &frequency, &normalVelocity, &randomVelocity, &particleSpacingScale, &lifetime) <= 0) continue;
    DebrisType type = StringToDebrisType(material);
    if (type != UnknownDebris) {
      DebrisTemplate *debris = LoadDebris(nif, scale, particleSpacingScale);
      if (debris) {
        debris->frequency = frequency;
        debris->normalVelocity = normalVelocity;
        debris->randomVelocity = randomVelocity;
        debris->lifetime = lifetime;
        DAT_1458e10e8[type].Append(debris);
      }
    } else if (!_strnicmp("CREATURE", material, 8)) {
      char creatureName[256], matType[256];
      int formId = 0, countMin = 0, countMax = 0;
      float strengthMin = 1.0f, strengthMax = 1.0f;
      if (sscanf(buf, "%s %s %d %s %f %f %d %d", material, creatureName, &formId, matType, &strengthMin, &strengthMax, &countMin, &countMax) > 1) {
        type = StringToDebrisType(matType);
        if (type == UnknownDebris) continue;
        CreatureDebris *debris = new CreatureDebris;
        debris->creatureName = new char[strlen(creatureName)+1];
        strcpy(debris->creatureName, creatureName);
        debris->formId = formId;
        debris->matType = type;
        debris->strengthMin = strengthMin;
        debris->strengthMax = strengthMax;
        debris->countMin = countMin;
        debris->countMax = countMax;
        DAT_1458e1118.Append(debris);
      }
    } else {
      char weapon[256];
      int countMin = 0, countMax = 0;
      float strengthMin = 1.0f, strengthMax = 1.0f, radius = 1.0f, bias = 1.0f;
      if (sscanf(buf, "%s %f %f %f %f %d %d", weapon, &strengthMin, &strengthMax, &radius, &bias, &countMin, &countMax) > 1) {
        WeaponDebris *debris = new WeaponDebris;
        debris->weapon = new char[strlen(weapon)+1];
        strcpy(debris->weapon, weapon);
        debris->strengthMin = strengthMin;
        debris->strengthMax = strengthMax;
        debris->radius = radius;
        debris->bias = bias;
        debris->countMin = countMin;
        debris->countMax = countMax;
        DAT_1458e1100.Append(debris);
      }
    }
  }
  fclose(file);
}
}
}   // namespace f4m_14025fa40

// @f4 0x14025ffd0
namespace f4m_14025ffd0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14025ffd0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14025ffd0
