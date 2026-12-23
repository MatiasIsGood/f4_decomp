// src/f4staging/f4blk_140d40000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>

// @f4 0x140d400c0
namespace f4m_140d400c0 {
char* FUN_14204ab30();
void FUN_14204cb90(char*, char*, uint32_t);
extern char* DAT_1458d0ac8;
extern uint8_t DAT_145aa4264;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d400c0(int32_t arg0)
{
    if (arg0 >= 0) {
        if (arg0 > 1) {
            if (arg0 == 2) {
                uint8_t value4 = DAT_145aa4264;
                if (value4 != 0) {
                    char* value5 = DAT_1458d0ac8;
                    if (value5 != 0) {
                        char* result6 = FUN_14204ab30();
                        FUN_14204cb90(value5, result6, 3);
                        DAT_145aa4264 = 0;
                        return;
                    }
                    return;
                }
            }
        } else {
            uint8_t value1 = DAT_145aa4264;
            if (value1 == 0) {
                char* value2 = DAT_1458d0ac8;
                if (value2 != 0) {
                    DAT_145aa4264 = 1;
                    char* result3 = FUN_14204ab30();
                    FUN_14204cb90(value2, result3, 1);
                }
                return;
            }
        }
    }
}
}   // namespace f4m_140d400c0

// @f4 0x140d40170
namespace f4m_140d40170 {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int FUN_140d40170()
{
    return 0;
}
}   // namespace f4m_140d40170

// @f4 0x140d40780
namespace f4m_140d40780 {
extern "C" void* FUN_140408580(void* self);
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char* dest, size_t size, const char* src);

struct Obj_140d40780 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct RefCounted_140d40780 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140d40780(char* buffer, void* arg)
{
    if (arg == nullptr) {
        return;
    }
    Obj_140d40780* obj = static_cast<Obj_140d40780*>(FUN_140408580(arg));
    if (obj != nullptr) {
        _InterlockedIncrement(&obj->refCount);
        void** vtbl = *reinterpret_cast<void***>(obj);
        const char* s1 = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(obj);
        if (s1 != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(obj);
            const char* s2 = reinterpret_cast<const char*(*)(void*)>(vtbl2[0x3a])(obj);
            char local[0x100];
            FUN_1400431d0(local, 0xff, "%s :: %s", s2, buffer);
            strcat_s(local, 0xff, buffer);
        }
        RefCounted_140d40780* rc = reinterpret_cast<RefCounted_140d40780*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl3 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl3[1])(rc);
        }
    }
}
}   // namespace f4m_140d40780

// @f4 0x140d40840
namespace f4m_140d40840 {
// `anonymous namespace'::ShaderTimer(int iDelta, bool abMenuMode)
// src: PC_PDB_2019 0x140d40840 (Game/Misc/Main.cpp)
// The time value a shader timer source reads: frame count, two engine timers (zero in menu mode),
// the millisecond clock in seconds, or the game hour in seconds.

// src: PC_PDB_2019 (Calendar)
class Calendar
{
public:
    float GetHour() const { return FUN_140d1dae0(); }
    float FUN_140d1dae0() const;   // GetHour (not bound yet)
};

extern Calendar* DAT_1458d0ac0;            // Calendar::pinstanceS
extern unsigned int DAT_145aa44f0;         // uiframeCount
extern float DAT_145b5b6d0;
extern float DAT_145b5b6d4;
extern unsigned __int64 DAT_145b5b6d8;

namespace
{
    float ShaderTimer(int iDelta, bool abMenuMode)
    {
        if (iDelta == 4)
            return (float)DAT_145aa44f0++;
        if (iDelta == 3)
            return DAT_145b5b6d4;
        if (iDelta == 2)
        {
            if (abMenuMode)
                return 0.0f;
            return (float)DAT_145b5b6d8 * 0.001f;
        }
        if (iDelta == 1)
        {
            if (abMenuMode)
                return 0.0f;
            return DAT_145b5b6d0;
        }
        if (iDelta == 0)
        {
            float fSeconds;
            if (DAT_1458d0ac0)
                fSeconds = DAT_1458d0ac0->GetHour() * 60.0f * 60.0f;
            else
                fSeconds = 0.0f;
            return fSeconds;
        }
        return 0.0f;
    }
}
}   // namespace f4m_140d40840

// @f4 0x140d40910
namespace f4m_140d40910 {
uint64_t FUN_141ba5830(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140d40910_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_140d40910(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = arg1;
    if (!(arg1 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg1)->value);
    }
    const uint64_t callResult231 = FUN_141ba5830(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value281 = outputValue1;
    if (value281 == 0) {
        return callResult231;
    } else {
        const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (atomicValue381 != 0) {
            return callResult231;
        } else {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value281);
            const uint64_t callResult471 = reinterpret_cast<DispatchInterface140d40910_2f*>(value281)->Invoke();
            return callResult471;
        }
    }
}
}   // namespace f4m_140d40910

// @f4 0x140d40950
namespace f4m_140d40950 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetLogicalDriveStringsA(unsigned long, char*);
extern "C" __declspec(dllimport) unsigned int __stdcall GetDriveTypeA(const char*);
extern "C" __declspec(dllimport) int _access(const char*, int);
int FormatTextBuffer(char*, uint64_t, const char*, ...);
extern char DAT_145aa4265;
bool InitCopyProtection()
{
    char drives[0x110];
    char path[0x104];
    GetLogicalDriveStringsA(0x200, drives);
    bool found = false;
    DAT_145aa4265 = 0;
    for (size_t offset = 0; drives[offset]; offset += strlen(drives + offset) + 1) {
        if (DAT_145aa4265) break;
        const char* drive = drives + offset;
        if (GetDriveTypeA(drive) == 5) {
            FormatTextBuffer(path, sizeof(path), "%sFalloutLauncher.exe", drive);
            if (_access(path, 0) == 0) DAT_145aa4265 = *drive;
            found = true;
        }
    }
    return found;
}
}   // namespace f4m_140d40950

// @f4 0x140d40c00
namespace f4m_140d40c00 {
// Same code as 0x142302720 (matched). Original name unknown.
int FUN_140d40c00(void* self) { return 1; }
}   // namespace f4m_140d40c00

// @f4 0x140d40c10
namespace f4m_140d40c10 {
class BSScaleformRenderer
{
public:
    void ClearRenderTargets();
};
struct ScaleformManagerInstance
{
    uint64_t unk00, unk08, unk10;
    BSScaleformRenderer* renderer;  // 0x18
};
extern ScaleformManagerInstance* DAT_1458de410;     // the Scaleform manager

// Renderer callback installed by Main_InitRenderer: clears the render targets of the interface.
void FUN_140d40c10()
{
    if (DAT_1458de410)
        DAT_1458de410->renderer->ClearRenderTargets();
}
}   // namespace f4m_140d40c10

// @f4 0x140d40c30
namespace f4m_140d40c30 {
typedef uint64_t (*Callback1)(void *);
extern uint32_t DAT_145aa4258;

uint64_t FUN_140d40c30(uint64_t argument1,int64_t *argument2,uint8_t *argument3)
{
  int64_t value1;

  if (((int64_t *)*argument2 == (int64_t *)0x0) ||
      (((value1 = ((Callback1)(*(uint64_t *)(*(int64_t *)*argument2 + 0x460)))((void *)*argument2), value1 == 0 &&
        (*(char *)(*argument2 + 0x10a) != '\x01')) || (*(int64_t *)(*argument2 + 0xb8) == 0)))) {
    *argument3 = 1;
    return 1;
  }
  if (*(char *)(*(int64_t *)(*argument2 + 0xb8) + 0x44) == '\b') {
    DAT_145aa4258 = DAT_145aa4258 + 1;
    return 1;
  }
  return 1;
}
}   // namespace f4m_140d40c30

// @f4 0x140d40cb0
namespace f4m_140d40cb0 {
struct FUN_140d40cb0_Marker {
    char unknown0[0x44];
    uint8_t kind;
};

class FUN_140d40cb0_Actor {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot00A();
    virtual void Slot00B();
    virtual void Slot00C();
    virtual void Slot00D();
    virtual void Slot00E();
    virtual void Slot00F();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot01A();
    virtual void Slot01B();
    virtual void Slot01C();
    virtual void Slot01D();
    virtual void Slot01E();
    virtual void Slot01F();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot02A();
    virtual void Slot02B();
    virtual void Slot02C();
    virtual void Slot02D();
    virtual void Slot02E();
    virtual void Slot02F();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot03A();
    virtual void Slot03B();
    virtual void Slot03C();
    virtual void Slot03D();
    virtual void Slot03E();
    virtual void Slot03F();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot04A();
    virtual void Slot04B();
    virtual void Slot04C();
    virtual void Slot04D();
    virtual void Slot04E();
    virtual void Slot04F();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot05A();
    virtual void Slot05B();
    virtual void Slot05C();
    virtual void Slot05D();
    virtual void Slot05E();
    virtual void Slot05F();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot06A();
    virtual void Slot06B();
    virtual void Slot06C();
    virtual void Slot06D();
    virtual void Slot06E();
    virtual void Slot06F();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot07A();
    virtual void Slot07B();
    virtual void Slot07C();
    virtual void Slot07D();
    virtual void Slot07E();
    virtual void Slot07F();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot08A();
    virtual void Slot08B();
    virtual void* GetOwner();

    char unknownB0[0xb0];
    FUN_140d40cb0_Marker* marker;
    char unknownC0[0x4a];
    uint8_t mode;
};

struct FUN_140d40cb0_Holder {
    FUN_140d40cb0_Actor* actor;

    int FUN_140d40cb0(uint8_t* fallback);
};

extern uint32_t DAT_145aa4258;

// Counts the actor when it has an owner or is in mode 1 and carries a kind-8 marker; otherwise raises the fallback flag.
int FUN_140d40cb0_Holder::FUN_140d40cb0(uint8_t* fallback)
{
    if (actor && (actor->GetOwner() || actor->mode == 1)) {
        FUN_140d40cb0_Marker* current = actor->marker;
        if (current) {
            if (current->kind == 8) {
                DAT_145aa4258++;
                return 1;
            }
            return 1;
        }
    }
    *fallback = 1;
    return 1;
}
}   // namespace f4m_140d40cb0

// @f4 0x140d40d40
namespace f4m_140d40d40 {
extern void* DAT_1458d0888;
extern void* DAT_145a735c8;
void FUN_14018c340(void*);
void FUN_140cf14c0(void*);

void FUN_140d40d40()
{
    FUN_14018c340(DAT_1458d0888);
    FUN_140cf14c0(DAT_145a735c8);
}
}   // namespace f4m_140d40d40

// @f4 0x140d40d70
namespace f4m_140d40d70 {
struct Object;

struct Object
{
	unsigned char u0;
};

extern unsigned __int64 DAT_145aa4388;
unsigned char FUN_140e9ac60(unsigned __int64);

void FUN_140d40d70(Object* apThis)
{
	unsigned char r0 = FUN_140e9ac60(DAT_145aa4388);
	unsigned __int64 v0 = r0;
	apThis->u0 = (unsigned char)v0;
}
}   // namespace f4m_140d40d70

// @f4 0x140d40db0
namespace f4m_140d40db0 {
// src: Windows SDK (winuser.h), declared by hand: the build has no SDK headers
struct HWND__;
typedef HWND__* HWND;

struct tagPOINT
{
    long x;
    long y;
};

struct tagMSG
{
    HWND hwnd;
    unsigned int message;
    unsigned __int64 wParam;
    __int64 lParam;
    unsigned long time;
    tagPOINT pt;
    unsigned long lPrivate;
};
typedef tagMSG MSG;

enum { PM_REMOVE = 0x0001 };

extern "C" __declspec(dllimport) int __stdcall PeekMessageA(MSG* lpMsg, HWND hWnd, unsigned int wMsgFilterMin, unsigned int wMsgFilterMax, unsigned int wRemoveMsg);
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(const MSG* lpMsg);
extern "C" __declspec(dllimport) __int64 __stdcall DispatchMessageA(const MSG* lpMsg);

// src: PC_PDB_2019 (BSJobs::JobList, only the functions used here)
namespace BSJobs
{
    class JobList
    {
    public:
        void AddJob(void (*apJob)(void*), void* apData, const char* apName);
        void Submit(JobList* apWaitFor, bool abHighPriority);
        bool TryWait();
    };
}

// src: PC_PDB_2019 (BSJobs::JobList::Reset; not bound in the shared symbol map yet)
void FUN_141b50560(BSJobs::JobList* apList);

// the job list that positions the player
extern BSJobs::JobList DAT_145aa43b8;

// src: PC_PDB_2019 0x140d40db0 (Game/Misc/Main.cpp)
// Runs the player-positioning job and pumps the window messages until it is done; returns the job's result.
namespace PositionPlayerJob
{
    void JobFn(void* apData);
    bool Run();

    bool Run()
    {
        bool bResult = false;
        DAT_145aa43b8.AddJob(JobFn, &bResult, 0);
        DAT_145aa43b8.Submit(0, false);
        while (!DAT_145aa43b8.TryWait())
        {
            MSG kMsg;
            memset(&kMsg, 0, sizeof(kMsg));
            while (PeekMessageA(&kMsg, 0, 0, 0, PM_REMOVE))
            {
                TranslateMessage(&kMsg);
                DispatchMessageA(&kMsg);
            }
        }
        FUN_141b50560(&DAT_145aa43b8);
        return bResult;
    }
}
}   // namespace f4m_140d40db0
