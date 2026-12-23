// src/f4staging/f4blk_140d30000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>

// @f4 0x140d38700
namespace f4m_140d38700 {

struct FloatTriple_140d38700 {
    float x;             
    float y;             
    float z;             
};

struct BSScaleformRenderer {
    uint8_t unknown00[0x390];
    uint8_t initialized;
    void Initialize();
};

struct EngineGlobals_140d38700 {
    uint8_t unknown00[0x18];           
    BSScaleformRenderer* root;        
};

struct HighActorCuller {
    uint8_t unknown00[1];
    void Run(class NiCamera* camera);
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiCamera;

struct Manager_140d38700 {
    uint8_t unknown00[0x140]; 
    NiPointer<NiCamera> unk140;             
};

struct ProviderVtable_140d38700 {
    uint8_t unknown00[0x460];              
    void* (*unk460)(void* provider);       
};

struct Provider_140d38700 {
    ProviderVtable_140d38700* vtable;      
    uint8_t unknown08[0xc8];               
    FloatTriple_140d38700 color;           
};

extern EngineGlobals_140d38700* DAT_1458de410;
extern uint8_t DAT_1461e0900;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_1458d0880;
extern uint8_t DAT_14384fd30;
extern void* DAT_1458d0ad8;
extern Provider_140d38700* DAT_145aa4388;
extern NiPointer<Manager_140d38700> DAT_145aa4358;
extern void* DAT_1458ceb28;
extern FloatTriple_140d38700 DAT_145c08da0;
extern float DAT_145c08e30;
extern float DAT_145c08e34;
extern float DAT_145c08e38;
extern bool DAT_14378ebd0;
extern uint32_t DAT_145aa4678;
extern HighActorCuller DAT_145aa4530;
extern uint8_t DAT_142bda7b0;
extern void* DAT_1458d0898;
extern void* DAT_146593be8;
extern bool DAT_145aa425c;
extern bool DAT_145aa4266;
extern uint32_t DAT_145aa4270;
extern uint32_t DAT_14378eba0;
extern uint8_t DAT_14378eb98;
extern const char* DAT_14378eb88;
extern uint32_t DAT_14378eb70;
extern float DAT_145b5b6c8;
extern float DAT_142c54438;
extern float DAT_142c48d60;
extern uint8_t DAT_14378eaf8;
extern uint8_t DAT_14378eae0;
extern uint8_t DAT_146723032;
extern uint8_t DAT_146723033;
extern uint8_t DAT_146723034;

void FUN_141d0b390(void* renderer);
void FUN_141d0b420(void* renderer, uint32_t mode);
void FUN_141d0b3b0(void* renderer);
void FUN_140679c10(void* manager);
void FUN_14289cb60();
void FUN_141d11da0(void* renderer);
void FUN_141d318b0(void* targets, int target, int index, int mode);
void FUN_141d31940(void* targets, int target, int index, int depth, bool flag);
bool FUN_1412a7bf0(void* manager);
void FUN_141b0f450(uint64_t* heap, int* state);

void FUN_141b14720(void* scrapHeap);
void FUN_140ae2790(NiCamera* context);
bool FUN_14124e7f0(void* manager, int mode);
void FUN_140e92b90(void* target);
void FUN_142936bcc(void* target);
class Main {
public:
    void Swap();
    void DrawWorld_And_UI(bool abBackground);
protected:
    void DrawWorld_PreRender(int aiMode);
};
void FUN_141d0b770(void* renderer, float first, float second, float third, float fourth);
void FUN_141d31b20(void* targets);
void FUN_141d0b760(void* renderer);
void FUN_1420437b0(void* object);
void FUN_1424840d0(void* object);
void FUN_140ae6c70(uint32_t mode);
void FUN_142043a80(void* object);
void FUN_142043af0(void* object);
void FUN_1427da8f0(uint32_t mode, uint32_t value);
void FUN_140d56710(uint32_t mode, uint32_t index, uint32_t value);
bool FUN_1412a7c10(void* manager);
void FUN_141c91e10(void* path);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void FUN_141b63170(uint32_t stage);
void FUN_141cde720(Manager_140d38700* manager);
void FUN_141d0b670(void* renderer);

// src: PC_PDB_2019 0x140d38700
void Main::Swap()
{
    if (!DAT_1458de410->root->initialized)
        DAT_1458de410->root->Initialize();

    FUN_141d0b390(&DAT_1461e0900);
    FUN_141d0b420(&DAT_1461e0900, 0);
    if (DAT_1458d0880)
    {
        FUN_141d0b3b0(&DAT_1461e0900);
        FUN_140679c10(DAT_1458d0880);
        FUN_141d0b390(&DAT_1461e0900);
    }
    FUN_14289cb60();
    FUN_141d11da0(&DAT_1461e0900);
    FUN_141d318b0(&DAT_14384fd30, 0, -1, 3);
    uint32_t surface = 0;
    FUN_141d31940(&DAT_14384fd30, 0, surface + 3, surface, false);

    bool queued = FUN_1412a7bf0(DAT_1458d0ad8);
    if (DAT_145aa425c && DAT_145aa4388 && DAT_145aa4388->vtable->unk460(DAT_145aa4388) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14720(reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->GetThreadScrapHeap());
        FUN_140ae2790(DAT_145aa4358->unk140);
        FloatTriple_140d38700* tint = FUN_14124e7f0(DAT_1458ceb28, 0) ? &DAT_145aa4388->color : &DAT_145c08da0;
        DAT_145c08e30 = tint->x;
        DAT_145c08e34 = tint->y;
        DAT_145c08e38 = tint->z;
        if (DAT_14378ebd0)
        {
            if (!(DAT_145aa4678 & 1))
            {
                DAT_145aa4678 |= 1;
                FUN_140e92b90(&DAT_145aa4530);
                FUN_142936bcc(&DAT_142bda7b0);
            }
            NiCamera* camera = DAT_145aa4358->unk140;
            // Q14: the null-or-camera select gives the camera load a second use, which keeps the
            // scene graph pointer in its own register.
            DAT_145aa4530.Run(camera ? camera : 0);
        }
        DAT_146723032 = DAT_14378eaf8;
        DAT_146723033 = 1;
        DAT_146723034 = DAT_14378eae0;
        DrawWorld_PreRender(0);
        DrawWorld_And_UI(false);
    }
    else
    {
        FUN_141d0b3b0(&DAT_1461e0900);
        FUN_141b63170(3);
        FUN_141b63170(4);
        FUN_141b63170(5);
        FUN_141d0b390(&DAT_1461e0900);
        FUN_141d0b770(&DAT_1461e0900, 0.0f, 0.0f, 0.0f, DAT_142c48d60);
        FUN_141d318b0(&DAT_14384fd30, 0, 0, 0);
        FUN_141d31b20(&DAT_14384fd30);
        FUN_141d0b760(&DAT_1461e0900);
        FUN_1420437b0(DAT_1458d0898);
        FUN_1424840d0(DAT_146593be8);
        FUN_140ae6c70(0);
        FUN_142043a80(DAT_1458d0898);
        FUN_142043af0(DAT_1458d0898);
    }

    if (queued)
    {
        FUN_1427da8f0(0, 0x3f);
        uint32_t mode = 3;
        FUN_140d56710(0, mode, mode + 0x3c);
    }
    else if (FUN_1412a7c10(DAT_1458d0ad8))
    {
        char path[0x104];
        DAT_145aa4266 = !DAT_145aa4266;
        if (DAT_145aa4266)
        {
            ++DAT_14378eba0;
            DAT_145aa4270 = 0;
            FUN_141c91e10(&DAT_14378eb98);
            FormatTextBuffer(path, sizeof(path), "%s%03d", DAT_14378eb88, DAT_14378eba0);
            CreateDirectoryA(path, 0);
            uint32_t interval = DAT_14378eb70;
            if (interval != 0)
                DAT_145b5b6c8 = DAT_142c54438 / static_cast<float>(interval);
            else
                DAT_145b5b6c8 = 0.0f;
        }
        else
        {
            DAT_145b5b6c8 = 0.0f;
        }
    }

    FUN_141b63170(6);
    FUN_141cde720(DAT_145aa4358);
    FUN_141d0b670(&DAT_1461e0900);
    FUN_141d0b3b0(&DAT_1461e0900);
    FUN_141b63170(7);
}
}   // namespace f4m_140d38700

// @f4 0x140d38af0
namespace f4m_140d38af0 {
struct Object;

struct Object
{
	char pad00[0x2a];
	unsigned char u2a;
	char pad2b[0x1a5];
	unsigned char u1d0;
};

extern float DAT_145b5b6d0;
void FUN_1409c0410(float);
unsigned __int64 FUN_140e61420(float);
void FUN_1409c4630(float);

void FUN_140d38af0(Object* apThis)
{
	if (!apThis->u1d0)
	{
	if (!apThis->u2a)
	{
	float v0 = DAT_145b5b6d0;
	FUN_1409c0410(v0);
	unsigned __int64 r1 = FUN_140e61420(v0);
	unsigned __int64 v1 = r1;
	FUN_1409c4630(v0);
	}
	}
}
}   // namespace f4m_140d38af0

// @f4 0x140d38de0
namespace f4m_140d38de0 {
// Pumps the thread's window messages.
void FUN_140d38de0() {
    MSG message;
    memset(&message, 0, sizeof(message));
    while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE)) {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }
}
}   // namespace f4m_140d38de0

// @f4 0x140d38e60
namespace f4m_140d38e60 {
// Main per-frame update: pauses or runs the world depending on open menus,
// then ticks input, the player, sky, audio, UI, jobs and the renderer.

extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int key);

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextScope
{
    explicit ContextScope(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ContextScope() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

class ScrapHeap;
class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* heap, int* initState);
void FUN_141b14720(ScrapHeap* heap);
void FUN_141b14730(ScrapHeap* heap);

static inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct UI
{
    bool FUN_142042160(void* menuName);
    uint8_t  unk000[0x1e0];
    uint32_t menuMode;           // +0x1e0
};
extern UI* DAT_1458d0898;

struct Main
{
    void OnIdle();
    uint8_t unk00[0x2a];
    bool    bFreezeTime;              // +0x2a
    bool    bFreezeNextFrame;        // +0x2b
    uint8_t unk2c[0x1a4];
    bool    bInMenuMode;          // +0x1d0
    bool    bInDialog;              // +0x1d1
};
extern Main* DAT_145aa4278;

struct Cell
{
    uint8_t  unk00[0x14];
    uint32_t formID;             // +0x14
    uint8_t  unk18[0x28];
    uint8_t  cellFlags;          // +0x40
};

struct Player
{
    void**  vtbl;
    uint8_t unk08[0xb0];
    Cell*   parentCell;          // +0xb8
    uint8_t unkC0[0x10];
    float   position[3];         // +0xd0
};
extern Player* DAT_145aa4388;
extern Cell* DAT_145aa44f8;

struct RenderCamera
{
    uint8_t  unk00[0x184];
    uint32_t viewport[4];        // +0x184
};
struct WorldRoot
{
    void**        vtbl;
    uint8_t       unk08[0x138];
    RenderCamera* camera;        // +0x140
};
extern WorldRoot* DAT_145aa4358;

struct IOManager
{

    uint8_t unk00[0x1430];
    volatile long queuedTaskCount;             // +0x1430
};
extern IOManager* DAT_145fff088;

struct TES
{
    uint8_t unk00[0x58];
    void*   unk58;               // +0x58
};
extern TES* DAT_145aa4288;

struct VATS
{
    uint8_t unk00[0x40];
    int     mode;               // +0x40
};
extern VATS* DAT_1458e2a30;

struct PipboyCompanionService
{
    uint8_t  unk00[0x1ac];
    uint32_t unk1ac;             // +0x1ac
};
extern PipboyCompanionService* DAT_145a5fe10;

extern float DAT_145b5b6d0;
extern float DAT_145b5b6d4;
extern void* DAT_145b5b6d8;
extern void* DAT_145aa41d8;
extern void* DAT_145aa4708;
extern void* DAT_145a6bda0;
extern void* DAT_1458ceb28;
extern bool  DAT_145aa425d;
extern bool  DAT_145aa425c;
extern void* DAT_1458d0aa8;
extern bool  DAT_145aa4500;
extern bool  DAT_145aa4267;
extern bool  DAT_145adbe0f;
extern bool  DAT_145aa42ac;
extern void* DAT_1458d0888;
extern void* DAT_145a735c8;
extern bool  DAT_14378e660;
extern uint32_t DAT_146721cc4;
extern void* DAT_1458d0ac0;
extern void* DAT_1459da120;
extern float DAT_145ac7a08;
extern float DAT_145ac7a0c;
extern uint32_t DAT_14378e3a8;
extern uint32_t DAT_145ac66d4;
extern uint32_t DAT_1438c4e6c;
extern void* DAT_1458d0778;
extern void* DAT_1458d3308;
extern void* DAT_1459d9dc8;
extern void* DAT_145a5f668;
extern void* DAT_145a62f40;
extern void* DAT_1459da218;
extern void* DAT_145a5fa60;
extern void* DAT_145a59238;
extern void* DAT_1458cee98;
extern bool  DAT_146541f94;
extern void* DAT_1458d4660;
extern uint32_t DAT_1438c50f8;
extern uint32_t DAT_1438c50fc;
extern uint32_t DAT_1438c5100;
extern uint32_t DAT_1438c5104;
extern void* DAT_1458cf080;
extern void* DAT_145a679f0;
extern float DAT_14378edc8;
extern float DAT_14378e528;
extern void* DAT_1458d0ad8;
extern void* DAT_145a67210;
extern void* DAT_1459d9dd0;
extern float DAT_14378e5e8;
extern float DAT_14378e5d0;
extern void* DAT_145ac64f0;
extern void* DAT_146733100;

void FUN_140d39c70(Main* main);
void FUN_1402680c0(float delta);
void FUN_14289a9e0(void* a, void* b);
void FUN_141b62fc0(void* a);
void FUN_140d3bf50(Main* main);
bool FUN_14124e7f0(void* a, int b);
void FUN_140d39e40(Main* main);
bool FUN_140d40db0();
void FUN_140cbcfe0();
void FUN_1427af6c0(void* a, bool b);
void FUN_1427af040(void* a);
bool FUN_140db4f80(Player* player);
void FUN_1400fb180(TES* tes, int a, bool b, bool c);
void FUN_141ca3a10(IOManager* a, int b);
void FUN_1400fb360(TES* tes, int a, int b, float c, bool d);
bool FUN_1403b3820(Cell* cell);
bool FUN_142809ea0();
bool FUN_1427afbe0(void* a, uint32_t id);
void FUN_14018c340(void* a);
void FUN_140cf14c0(void* a);
void FUN_140d3c920();
void FUN_140ea6590(Player* player);
void* FUN_14204b9d0();
void* FUN_14204b7f0();
void* FUN_14204c0f0();
void* FUN_14204c450();
void* FUN_14204b970();
void* FUN_14204b6d0();
void* FUN_14204af50();
void FUN_140d0cdf0();
void FUN_140d0cdc0();
void FUN_140d1d850(void* a, float delta);
void FUN_140d1a050(void* a, void* b);
void FUN_140cbcf70();
bool FUN_1427ae2d0(void* a);
void FUN_140d3c120(Main* main);
void FUN_140d3a330(Main* main, bool running);
void FUN_1403de9e0(bool menuMode);
void* FUN_14038ad70();
void FUN_1407ed610(void* a);
void FUN_1407f8de0(void* a, int b);
void FUN_141372150(void* a, float b);
void FUN_1413723b0(void* a, float b);
void FUN_141084740(void* a, bool b);
void FUN_140e147e0(Player* player, float b);
void FUN_140d397e0(Main* main);
void FUN_141b2be30(void* a, float b);
void FUN_14125bf90();
void FUN_140a51170(void* a);
void FUN_141b2d300(void* a, void* b);
void FUN_140a51200(void* a);
void FUN_140d39b30(Main* main);
void FUN_1401e4b30();
void FUN_140f0dd80(void* a, float delta);
void FUN_140d24480();
void FUN_141ba5950();
void FUN_140ae1e90(const char* text, int a, bool b, bool c);
bool FUN_140d414f0();
void FUN_1400f57c0(TES* tes, float* pos, bool a, int b);
void FUN_141b63170(int a);
void FUN_1401819f0(void* a);
float FUN_14124d1e0(void* a);
void FUN_1428201f0(WorldRoot* root, float a, int b, int c, bool d);
void FUN_1427d70e0(float a);
bool FUN_140cbce70(int a);
bool FUN_1401ef270();
void FUN_141b63210(int a, int b);
void FUN_140d39a60(Main* main);
void FUN_1425728f0(void* a);
void FUN_140d3a9c0(Main* main, float a);
void FUN_140d38700(Main* main);
void FUN_140cbcfa0();
void FUN_140c20420(void* a);
void FUN_1409fd170();
void FUN_142042430(UI* ui);
void FUN_142043530(UI* ui);
void FUN_1409fd380(PipboyCompanionService* a);
void FUN_14125b780();
void FUN_140d3a5a0(Main* main);
void FUN_1402681b0();
void FUN_1409c0410(float delta);
void FUN_140e61420(float delta);
void FUN_1409c4630(float delta);
void FUN_142486f30();
void FUN_140c8c570();
bool FUN_140e00bc0(Player* player);
void FUN_1408323b0(float a);
void FUN_140d399c0(Main* main, int a);
void FUN_1413724f0(void* a, float b);
void FUN_1404e4d40();
void FUN_140d57fa0(void* a, float b, int c);
void FUN_140685a60(void* a, bool b);
void FUN_1404e5190();
void FUN_1404e1630();
void FUN_141dc92e0() throw();
void FUN_14289e6e0(void* a);

// src: PC_PDB_2019 0x140d38e60
void Main::OnIdle()
{
    UI* ui;

    bInMenuMode = DAT_1458d0898->menuMode > 0;
    bool running = !bInMenuMode && !bFreezeTime;
    if (bInMenuMode)
        FUN_140d39c70(this);

    if ((!bInMenuMode || bInDialog) && !bFreezeTime)
        FUN_1402680c0(DAT_145b5b6d0);

    FUN_14289a9e0(DAT_145aa4708, DAT_145aa41d8);
    FUN_141b62fc0(DAT_145a6bda0);

    if ((GetAsyncKeyState(9) & 0x8000) && (GetAsyncKeyState(0x12) & 0x8000))
        return;

    if (bInMenuMode)
        FUN_140d3bf50(this);
    if (!bInMenuMode && bFreezeTime && FUN_14124e7f0(DAT_1458ceb28, 3))
        FUN_140d39e40(this);

    if (DAT_145aa425d)
    {
        if (FUN_140d40db0())
        {
            FUN_140cbcfe0();
            FUN_1427af6c0(DAT_1458d0aa8, true);
            FUN_1427af040(DAT_1458d0aa8);
        }
        else if (!FUN_140db4f80(DAT_145aa4388))
        {
            if (DAT_145aa4500)
            {
                if (DAT_145aa4267)
                {
                    DAT_145adbe0f = true;
                    FUN_1400fb180(DAT_145aa4288, 0, true, true);
                    FUN_141ca3a10(DAT_145fff088, 4);
                    FUN_1400fb360(DAT_145aa4288, 0, 0, -1.0f, true);
                    DAT_145aa4500 = false;
                    DAT_145aa42ac = false;
                }
            }
            else
            {
                Cell* cell = DAT_145aa4388->parentCell;
                if (cell && cell != DAT_145aa44f8 && !(cell->cellFlags & 1))
                {
                    if (!FUN_1403b3820(cell) || (!FUN_142809ea0() && !FUN_1427afbe0(DAT_1458d0aa8, cell->formID)))
                    {
                        DAT_145aa4500 = true;
                        DAT_145aa42ac = true;
                    }
                    DAT_145aa44f8 = cell;
                }
            }
        }
        FUN_14018c340(DAT_1458d0888);
        FUN_140cf14c0(DAT_145a735c8);
        FUN_140d3c920();
        FUN_140ea6590(DAT_145aa4388);
    }

    if (DAT_14378e660)
    {
        if (!bInMenuMode
            || (!(ui = DAT_1458d0898, ui->FUN_142042160(FUN_14204b9d0()))
             && !(ui = DAT_1458d0898, ui->FUN_142042160(FUN_14204b7f0()))
             && !(ui = DAT_1458d0898, ui->FUN_142042160(FUN_14204c0f0()))
             && !(ui = DAT_1458d0898, ui->FUN_142042160(FUN_14204c450()))
             && !(ui = DAT_1458d0898, ui->FUN_142042160(FUN_14204b970()))
             && !(ui = DAT_1458d0898, ui->FUN_142042160(FUN_14204b6d0()))))
        {
            long queuedTasks = DAT_145fff088->queuedTaskCount;
            if (queuedTasks == 0)
            {
                if (bInMenuMode)
                    FUN_140d0cdf0();
                else if (DAT_145aa4288->unk58
                         && !(ui = DAT_1458d0898, ui->FUN_142042160(FUN_14204af50())))
                    FUN_140d0cdf0();
                else
                    FUN_140d0cdc0();
            }
            else
                FUN_140d0cdc0();
        }
    }

    if (running)
        DAT_146721cc4 ^= 1;

    if (!bInMenuMode && !bFreezeTime)
    {
        ((void (*)(WorldRoot*, float))DAT_145aa4358->vtbl[69])(DAT_145aa4358, DAT_145b5b6d0);
        FUN_140d1d850(DAT_1458d0ac0, DAT_145b5b6d0);
        FUN_140d1a050(DAT_1459da120, DAT_145b5b6d8);
    }

    if (running)
    {
        DAT_145ac7a0c = DAT_145ac7a08;
        DAT_145ac7a08 = DAT_145ac7a08 + DAT_145b5b6d0;
        FUN_140cbcf70();
    }

    if (DAT_145aa425c)
    {
        if (!FUN_1427ae2d0(DAT_1458d0aa8))
            FUN_140d3c120(this);
        ui = DAT_1458d0898;
        if (!ui->FUN_142042160(FUN_14204b9d0()))
            FUN_140d3a330(this, !bInMenuMode && !bFreezeTime);
    }

    ++DAT_14378e3a8;
    DAT_145ac66d4 = 0;
    if (!bInMenuMode)
        ++DAT_1438c4e6c;
    FUN_1403de9e0(bInMenuMode);

    if (!running)
    {
        if (DAT_145aa425c)
        {
            FUN_1407ed610(FUN_14038ad70());
            FUN_1407f8de0(DAT_1458d0778, 0);
            FUN_141372150(DAT_1458d3308, 0.0f);
            FUN_1413723b0(DAT_1458d3308, 0.0f);
            FUN_141084740(DAT_1459d9dc8, true);
            FUN_140e147e0(DAT_145aa4388, 0.0f);
            FUN_140d397e0(this);
        }
        FUN_141b2be30(DAT_145a5f668, DAT_145b5b6d4);
        FUN_14125bf90();
        FUN_140a51170(DAT_145a62f40);
        FUN_141b2d300(DAT_145a5fa60, DAT_1459da218);
        FUN_141b2d300(DAT_145a5fa60, DAT_145a59238);
        FUN_140a51200(DAT_145a62f40);
    }

    if (DAT_145aa425c)
        FUN_140d39b30(this);
    if (!bInMenuMode && !bFreezeTime)
        FUN_1401e4b30();
    FUN_140f0dd80(DAT_1458cee98, DAT_145b5b6d0);
    if (bInMenuMode)
    {
        FUN_140d24480();
        FUN_141ba5950();
    }
    if (DAT_146541f94)
    {
        DAT_146541f94 = false;
        FUN_140ae1e90("Hitched from shader compile", 0, true, true);
    }
    if (!bInMenuMode && !bFreezeTime && !FUN_140d414f0())
        FUN_1400f57c0(DAT_145aa4288, DAT_145aa4388->position, true, 0);

    FUN_141b63170(0);
    FUN_141b63170(1);
    if (DAT_1458d4660)
        FUN_1401819f0(DAT_1458d4660);
    FUN_141b63170(2);

    RenderCamera* camera = DAT_145aa4358->camera;
    camera->viewport[0] = DAT_1438c50f8;
    camera->viewport[1] = DAT_1438c50fc;
    camera->viewport[2] = DAT_1438c5100;
    camera->viewport[3] = DAT_1438c5104;

    if (DAT_145aa425c)
    {
        float scale = FUN_14124d1e0(DAT_1458ceb28);
        if (DAT_1458e2a30->mode != 1)
        {
            FUN_1428201f0(DAT_145aa4358, scale, 0, 0, true);
            FUN_1427d70e0(scale);
        }
    }

    if (FUN_140cbce70(1))
    {
        if (FUN_1401ef270())
            FUN_141b63210(0, 3);
        FUN_141b63210(0, 0);
    }

    FUN_140d39a60(this);
    if (DAT_1458cf080)
        FUN_1425728f0(DAT_145a679f0);

    FUN_140d3a9c0(this, DAT_14378edc8 > DAT_14378e528 ? DAT_14378edc8 : DAT_14378e528);
    FUN_140d38700(this);

    bool busy = FUN_140cbce70(0);
    FUN_140cbcfa0();
    FUN_141b14720(GetMemoryManager()->GetThreadScrapHeap());

    if (!busy)
    {
        FUN_141b2d300(DAT_145a5fa60, DAT_1458d0ad8);
        FUN_141b2d300(DAT_145a5fa60, DAT_145a67210);
        FUN_141b2d300(DAT_145a5fa60, DAT_1458d0898);
        FUN_140c20420(DAT_1459d9dd0);
        FUN_1409fd170();
        FUN_142042430(DAT_1458d0898);
        FUN_142043530(DAT_1458d0898);
    }

    if (DAT_145a5fe10)
    {
        FUN_1409fd380(DAT_145a5fe10);
        DAT_145a5fe10->unk1ac = 0;
    }

    if (DAT_145aa4278->bFreezeNextFrame)
    {
        DAT_145aa4278->bFreezeNextFrame = false;
        DAT_145aa4278->bFreezeTime = true;
    }

    FUN_14125b780();
    FUN_140d3a5a0(this);

    if ((!bInMenuMode || bInDialog) && !bFreezeTime)
        FUN_1402681b0();

    if (!running)
    {
        if (!bInMenuMode && !bFreezeTime)
        {
            float delta = DAT_145b5b6d0;
            FUN_1409c0410(delta);
            FUN_140e61420(delta);
            FUN_1409c4630(delta);
        }
        FUN_142486f30();
        FUN_140c8c570();
        FUN_1408323b0((DAT_145aa4388 && FUN_140e00bc0(DAT_145aa4388)) ? DAT_14378e5e8 : 0.0f);
        if (DAT_145aa425c)
        {
            FUN_140d399c0(this, 0);
            FUN_1413724f0(DAT_1458d3308, 0.0f);
        }
        FUN_1404e4d40();
        FUN_140d57fa0(DAT_145ac64f0, DAT_14378e5d0 * 0.5f, 8);
        ui = DAT_1458d0898;
        if (ui->FUN_142042160(FUN_14204c0f0()))
            FUN_140685a60(((void* (*)(Player*))DAT_145aa4388->vtbl[129])(DAT_145aa4388), true);
    }

    FUN_141b14730(GetMemoryManager()->GetThreadScrapHeap());
    FUN_1404e5190();
    FUN_1404e1630();

    if (!bFreezeTime)
    {
        ContextScope scope(7);
        FUN_141dc92e0();
    }

    FUN_14289e6e0(DAT_146733100);
}
}   // namespace f4m_140d38e60
