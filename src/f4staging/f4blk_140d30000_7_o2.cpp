// src/f4staging/f4blk_140d30000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140d379e0
namespace f4m_140d379e0 {
struct AllocationContextScope_140d379e0 {
    int32_t saved;                       

    void Enter(int32_t context) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = context; }
    void Leave() { DAT_146a8c9c0 = saved; }
};

struct NodeProvider_140d379e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20();
};

struct ProviderList_140d379e0 {
    uint8_t unk00[0x128];                
    NodeProvider_140d379e0** entries;    
    uint16_t unk130;                     
    uint16_t count;                      
};

struct SkyState_140d379e0;
struct SceneNode_140d379e0;
struct GameWorld_140d379e0;
struct TreeManager_140d379e0;

extern "C" void FUN_141b0f450(void* heap, int* state);
extern "C" void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

extern "C" SkyState_140d379e0* FUN_140128cb0();
extern "C" GameWorld_140d379e0* FUN_1400f4700(GameWorld_140d379e0* self, const char* path,
                                    SceneNode_140d379e0* first, SceneNode_140d379e0* second,
                                    SkyState_140d379e0* sky, SceneNode_140d379e0* third);

extern "C" ProviderList_140d379e0* DAT_145aa4168;
extern "C" SceneNode_140d379e0* DAT_145aa41d8;
extern "C" SkyState_140d379e0* DAT_145aa4250;
extern "C" SceneNode_140d379e0* DAT_145aa4248;
extern "C" GameWorld_140d379e0* DAT_145aa4288;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void FUN_1400f5370(GameWorld_140d379e0* self);
extern "C" void* FUN_140180690(void* storage);
extern "C" void* FUN_1402ada70(void* storage);
extern "C" void* FUN_140694e90(void* storage);
extern "C" void FUN_140694ff0(TreeManager_140d379e0* manager, void* camera);
extern "C" void FUN_14018b890();
extern "C" void FUN_14037a0d0();
extern "C" void* FUN_1410840e0(void* storage);
extern "C" void* FUN_1407ee5b0(void* storage);
extern "C" void* FUN_1407f8980(void* storage);

extern "C" uint64_t DAT_145aa4738;
extern "C" void* DAT_145ac6100;
extern "C" uint8_t DAT_142d3bed8[];
extern "C" uint64_t DAT_1458d4660;
extern "C" uint8_t DAT_145aa8960;
extern "C" uint64_t DAT_1458d4bd0;
extern "C" uint8_t DAT_145aaac60;
extern "C" uint64_t DAT_1458d0890;
extern "C" uint8_t DAT_145ab3750;
extern "C" uint64_t DAT_1459d9dc8;
extern "C" uint8_t DAT_145ab3a50;
extern "C" uint64_t DAT_1458d32f8;
extern "C" uint8_t DAT_145ab35e0;
extern "C" uint64_t DAT_1458d0778;
extern "C" uint8_t DAT_145ab3640;

struct GatherData_140d379e0 {
    uint32_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint32_t unk18;                      
};

extern "C" void FUN_141ba3be0(SceneNode_140d379e0* node, GatherData_140d379e0* data);

struct Entry_140d379e0 {
    uint64_t unk00;                      
    const char* name;                    
};

extern "C" Entry_140d379e0* DAT_14378e3b0;
extern "C" Entry_140d379e0* DAT_14378e400;
extern "C" void* DAT_1458cf080;
extern "C" void* DAT_14378e408;

extern "C" void* FUN_140115390(void* manager, const char* name);
extern "C" void FUN_140132020(void* item, bool flag);
extern "C" bool FUN_140117d80(void* manager, int mode);
extern "C" int DAT_1400431d0(char* buffer, size_t size, const char* format, ...);

extern "C" void FUN_140d111e0();
extern "C" void FUN_140d3e620();
extern "C" void FUN_140116c20(void* manager, int mode);
extern "C" void FUN_141caee50();
extern "C" void FUN_1414813f0();
extern "C" void FUN_141b0e360(void* heap, int mode);
extern "C" void FUN_140d3e7d0();
extern "C" void FUN_140633430();
extern "C" void FUN_1401ef280();
extern "C" void FUN_14019bf90();

extern "C" float DAT_142c54438;
extern "C" float DAT_145b5b6c8;
extern "C" uint32_t DAT_14378e948;

class NiNode;
class Main {
public:
    void InitTES(NiNode* pScene);   // src: PC_PDB_2019 0x140d379e0
};

void Main::InitTES(NiNode* pScene)
{
    AllocationContextScope_140d379e0 context;

    context.Enter(0x56);
    void* sky = FUN_140128cb0();
    ProviderList_140d379e0* list = DAT_145aa4168;
    SceneNode_140d379e0* scene = DAT_145aa41d8;
    DAT_145aa4250 = (SkyState_140d379e0*)sky;
    SceneNode_140d379e0* node = (SceneNode_140d379e0*)list;
    if (node) {
        NodeProvider_140d379e0* child = list->count > 0 ? list->entries[0] : 0;
        node = child ? (SceneNode_140d379e0*)child->unk20() : 0;
    }

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x138, 0, false);
    GameWorld_140d379e0* tes;
    if (memory != 0)
        tes = FUN_1400f4700((GameWorld_140d379e0*)memory, "DATA\\", scene, node,
                            (SkyState_140d379e0*)DAT_145aa4250, DAT_145aa4248);
    else
        tes = 0;
    GameWorld_140d379e0* result = tes;
    DAT_145aa4288 = result;
    context.Leave();

    FUN_1400f5370(result);

    if (DAT_145aa4738 == 0) {
        DAT_145ac6100 = (void*)DAT_142d3bed8;
        DAT_145aa4738 = (uint64_t)&DAT_145ac6100;
    }

    context.Enter(0x5c);
    if (DAT_1458d4660 == 0)
        DAT_1458d4660 = (uint64_t)FUN_140180690(&DAT_145aa8960);
    context.Leave();

    if (DAT_1458d4bd0 == 0)
        DAT_1458d4bd0 = (uint64_t)FUN_1402ada70(&DAT_145aaac60);

    uint64_t trees = DAT_1458d0890;
    if (trees == 0) {
        trees = (uint64_t)FUN_140694e90(&DAT_145ab3750);
        DAT_1458d0890 = trees;
    }
    FUN_140694ff0((TreeManager_140d379e0*)trees, (void*)DAT_145aa4738);
    FUN_14018b890();
    FUN_14037a0d0();

    if (DAT_1459d9dc8 == 0)
        DAT_1459d9dc8 = (uint64_t)FUN_1410840e0(&DAT_145ab3a50);
    if (DAT_1458d32f8 == 0)
        DAT_1458d32f8 = (uint64_t)FUN_1407ee5b0(&DAT_145ab35e0);
    if (DAT_1458d0778 == 0)
        DAT_1458d0778 = (uint64_t)FUN_1407f8980(&DAT_145ab3640);

    {
        context.Enter(0x68);
        GatherData_140d379e0 data;
        data.unk00 = 0;
        data.unk08 = 0;
        data.unk10 = 0;
        data.unk18 = 0;
        FUN_141ba3be0(reinterpret_cast<SceneNode_140d379e0*>(pScene), &data);
        context.Leave();
    }

    bool found = false;
    Entry_140d379e0** it = &DAT_14378e3b0;
    do {
        Entry_140d379e0* entry = *it;
        if (entry->name != 0 && entry->name[0] != 0) {
            void* item = FUN_140115390(DAT_1458cf080, entry->name);
            if (item != 0) {
                FUN_140132020(item, true);
                found = true;
            }
        }
        ++it;
    } while (it != &DAT_14378e400);
    if (!found && !FUN_140117d80(DAT_1458cf080, 0)) {
        char buffer[0x104];
        DAT_1400431d0(buffer, 0x104, "%s.ESM", DAT_14378e408);
        void* item = FUN_140115390(DAT_1458cf080, buffer);
        if (item != 0)
            FUN_140132020(item, true);
    }

    FUN_140d111e0();
    FUN_140d3e620();
    FUN_140116c20(DAT_1458cf080, 0);
    FUN_141caee50();
    FUN_1414813f0();

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0e360(&DAT_1438cc980, 0);
    FUN_140d3e7d0();
    FUN_140633430();

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0e360(&DAT_1438cc980, 0);

    uint32_t value = DAT_14378e948;
    if ((uint32_t)(value - 1) <= 0xc6) {
        if (value)
            DAT_145b5b6c8 = DAT_142c54438 / (float)value;
        else
            *(uint32_t*)&DAT_145b5b6c8 = 0;
    }

    FUN_1401ef280();
    return FUN_14019bf90();
}
}   // namespace f4m_140d379e0
