// src/f4staging/f4blk_1418c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1418c3300
namespace f4m_1418c3300 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;
extern void FUN_1416dc710(void *self, hkMemoryAllocator &alloc);
extern void FUN_1416dc570(void *self);
extern void FUN_1417205b0(void *self);

struct hkbContext {
  char state[0x60];
};
struct GenerateWorkingData {
  char state[0x60];
};
struct OutputEntry {
  void *m_data;
  hkBool m_owned;
  char pad[7];
};
class hkbWorld {
  struct StepWorkingData {
    hkbContext *m_contexts;
    OutputEntry *m_outputs;
    GenerateWorkingData *m_generateWorkingData;
    int m_numCharacters;
    float m_deltaTime;
  };
  char pad[0x100];
  StepWorkingData *m_workingData;

protected:
  void deallocateWorkingData();
};

// src: PC_PDB_2019 0x1418c3300
void hkbWorld::deallocateWorkingData() {
  if (m_workingData->m_numCharacters > 0) {
    for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
      GenerateWorkingData &data = m_workingData->m_generateWorkingData[i];
      FUN_1416dc710(&data, DAT_14382a4d0);
      FUN_1416dc570(&data);
    }
    const int numData = m_workingData->m_numCharacters;
    GenerateWorkingData *dataArray = m_workingData->m_generateWorkingData;
    hkMemoryRouter::getInstance().heap().blockFree(dataArray, numData * (int)sizeof(GenerateWorkingData));
    for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
      const OutputEntry &entry = m_workingData->m_outputs[i];
      if (entry.m_owned) {
        void *p = entry.m_data;
        hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), p);
      }
    }
    const int numOut = m_workingData->m_numCharacters;
    OutputEntry *outArray = m_workingData->m_outputs;
    hkMemoryRouter::getInstance().heap().blockFree(outArray, numOut * (int)sizeof(OutputEntry));
    for (int i = 0; i < m_workingData->m_numCharacters; ++i) {
      FUN_1417205b0(&m_workingData->m_contexts[i]);
    }
    const int numCtx = m_workingData->m_numCharacters;
    hkbContext *ctxArray = m_workingData->m_contexts;
    hkMemoryRouter::getInstance().heap().blockFree(ctxArray, numCtx * (int)sizeof(hkbContext));
  }
  StepWorkingData *workingData = m_workingData;
  hkMemoryRouter::getInstance().heap().blockFree(workingData, sizeof(StepWorkingData));
  m_workingData = 0;
}
}   // namespace f4m_1418c3300

// @f4 0x1418c34d0
namespace f4m_1418c34d0 {
class hkbCharacter;
class hkbWorld;
struct hkbContext;
extern void FUN_1418c3560(float deltaTime, const hkbContext& context, hkbCharacter& character, hkbWorld* world);
struct hkbContext { hkbCharacter* m_character; char pad[0x58]; };
struct StepWorkingData { hkbContext* m_contexts; void* a; void* b; int m_numCharacters; float m_deltaTime; };
class hkbWorld {
public:
    void updateAllCharacters(float deltaTime);
    char pad[0x100];
    StepWorkingData* m_workingData;
};

// src: PC_PDB_2019 0x1418c34d0
void hkbWorld::updateAllCharacters(float deltaTime)
{
    for (int i = 0; i < m_workingData->m_numCharacters; i++) {
        FUN_1418c3560(deltaTime, m_workingData->m_contexts[i], *m_workingData->m_contexts[i].m_character, this);
    }
}
}   // namespace f4m_1418c34d0

// @f4 0x1418c3560
namespace f4m_1418c3560 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x38];
    Object4* m80; // +0x80
    uint8_t pad88[0x30];
    void* mb8; // +0xb8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*, float);
};


extern int DAT_145b02f18;
void* FUN_1416fde60(void*, void*, float);
void* FUN_14173ca50(void*, void*, void*);
void* FUN_1418c3b50(void*, void*, void*, unsigned char);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void FUN_1418c3560(float apArg1, void* apArg2, Object3* apArg3, void* apArg4)
{
    Object* result = (Object*)TlsGetValue(DAT_145b02f18);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TthkbWorld::updateCharacter";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    Object4* value6 = apArg3->m80;
    void* value7 = apArg3->mb8;
    if (apArg4 != 0)
    {
        void* value3 = value6;
        void* value4 = value7;
        FUN_1418c3b50(apArg4, apArg3, value7, 0);
        value6 = (Object4*)value3;
        value7 = value4;
    }
    FUN_14173ca50(value6, apArg2, value7);
    value6->vf8(apArg2, apArg1);
    if (apArg4 != 0)
    {
        FUN_1418c3b50(apArg4, apArg3, value7, 1);
    }
    FUN_14173ca50(value6, apArg2, value7);
    if (apArg3->m40 != 0)
    {
        FUN_1416fde60(apArg3->m40, apArg2, 0.0f);
    }
    Object* result8 = (Object*)TlsGetValue(DAT_145b02f18);
    if ((void*)result8->m8 < (void*)result8->m18)
    {
        Object2* value14 = result8->m8;
        result8->m8->m0 = "Et";
        value14->m8 = (int)__rdtsc();
        result8->m8 = (Object2*)&value14->m10;
    }
}
}   // namespace f4m_1418c3560
