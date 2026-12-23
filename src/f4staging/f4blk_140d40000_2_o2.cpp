// src/f4staging/f4blk_140d40000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include "Setting.h"
#include <string.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140d42030
namespace f4m_140d42030 {
void FUN_14011d180(void*);
void* FUN_141b41fe0(void*);

uint32_t FUN_140d42030(void*, void* object)
{
    FUN_14011d180(FUN_141b41fe0(object));
    return 1;
}
}   // namespace f4m_140d42030

// @f4 0x140d42060
namespace f4m_140d42060 {
void FUN_14011d180(void*);
void* FUN_141b41fe0();

uint32_t FUN_140d42060()
{
    FUN_14011d180(FUN_141b41fe0());
    return 1;
}
}   // namespace f4m_140d42060

// @f4 0x140d420a0
namespace f4m_140d420a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual __int64 s2();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual __int64 s8();
};

extern unsigned char DAT_145c08f18[];
__int64 FUN_140d4af90(__int64, __int64);

static __forceinline void Help_1(__int64& a0, float& v1009, float& v1010, float& v1011, __int64& v1012)
{
    *(float*)((char*)((__int64)(a0)) + 160) = (float)(v1009);
    *(float*)((char*)((__int64)(a0)) + 164) = (float)(v1010);
    *(float*)((char*)((__int64)(a0)) + 168) = (float)(v1011);
    v1012 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
}

void FUN_140d420a0(__int64 a0, __int64 a1)
{
    float v1004;
    float v1005;
    float v1006;
    __int64 v1007;
    __int64 v1008;
    float v1009;
    float v1010;
    float v1011;
    __int64 v1012;
    __int64 v1017;
    __int64 v1026;
    __int64 v1028;
    __int64 v1033;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    __int64 v1060;
    unsigned int v1074;
    __int64 v1079;
    __int64 v1084;
    if ((__int64)(a0) != (__int64)0) {
        v1004 = (float)(*(float*)((char*)((__int64)(a0)) + 160));
        v1005 = (float)(*(float*)((char*)((__int64)(a1)) + 4));
        v1006 = (float)(*(float*)((char*)((__int64)(a1)) + 8));
        std::atomic_signal_fence(std::memory_order_seq_cst);
        v1007 = (__int64)((__int64)(a1));
        v1008 = (__int64)((__int64)(a0));
        v1009 = (float)(v1004 + (float)*(float*)((char*)((__int64)(a1))));
        v1010 = (float)(v1005 + (float)*(float*)((char*)((__int64)(a0)) + 164));
        v1011 = (float)(v1006 + (float)*(float*)((char*)((__int64)(a0)) + 168));
        Help_1(a0, v1009, v1010, v1011, v1012);
        v1017 = (__int64)((__int64 (*)(float, float, float))(*(__int64*)((char*)(v1012) + 32)))((float)(v1011), (float)(v1010), (float)(v1009));
        v1026 = (__int64)(v1017);
        if (v1017 != (__int64)0) {
            *(__int64*)((char*)(v1008) + 264) |= (__int64)2048;
            *(int*)((char*)(v1008) + 188) = (int)((int)1065353216);
            (*(__int64*)((char*)(v1017)));
            v1028 = (__int64)(v1017);
            v1033 = (__int64)((vc0*)(v1028))->s2();
            v1042 = (__int64)((__int64)DAT_145c08f18);
            if (v1033 == v1042) {
                v1043 = (__int64)(v1007);
                v1044 = (__int64)(v1026);
                v1033 = (__int64)FUN_140d4af90((__int64)(v1044), (__int64)(v1043));
            }
            v1057 = (unsigned int)((unsigned int)0);
            if ((unsigned short)(v1057) >= (unsigned short)*(unsigned short*)((char*)(v1026) + 306)) goto L140d421a3;
            do {
                v1058 = (__int64)(*(__int64*)((char*)(v1026) + 296));
                v1059 = (__int64)(v1007);
                v1060 = (__int64)(*(__int64*)((char*)(v1058) + (v1057)*8));
                FUN_140d420a0((__int64)(v1060), (__int64)(v1059));
                v1074 = (unsigned int)(*(unsigned short*)((char*)(v1026) + 306));
                v1057 = (unsigned int)((unsigned int)(v1057) + (unsigned int)1);
            } while ((unsigned int)(v1057) < v1074);
            return;
        }
        (*(__int64*)((char*)(v1008)));
        v1079 = (__int64)(v1008);
        v1084 = (__int64)((vc1*)(v1079))->s8();
        if (v1084 != (__int64)0) {
            *(__int64*)((char*)(v1008) + 264) |= (__int64)2048;
            *(int*)((char*)(v1008) + 188) = (int)((int)1065353216);
        }
        L140d421a3:;
    }
    return;
}
}   // namespace f4m_140d420a0

// @f4 0x140d421c0
namespace f4m_140d421c0 {
// Registers the player object's event sinks.
// src: PDB 1.10.155

extern "C" void FUN_14073d4e0(void* eventSource, void* sink);
extern "C" void FUN_1402498d0(void* eventSource, void* sink);

// src: PDB 1.10.155
struct EventSinkHolder8
{
    char pad0[8];
    void* eventSink;
};

struct EventSinkHolder20
{
    char pad0[0x20];
    void* eventSink;
};

// src: PDB 1.10.155
struct PlayerCharacter
{
    char pad0[0x578];
    void* positionPlayerEventSource;
    char pad580[0x50];
    void* pickRefUpdateEventSource;
};

extern "C" PlayerCharacter* DAT_145aa4388;   // pPlayer.m_pObject
extern "C" void* DAT_145aa4278;              // appMain
extern "C" void* DAT_1458ceb30;              // MenuTopicManager::pinstanceS
extern "C" void* DAT_145aa4288;              // tes
extern "C" void* DAT_1458d3308;              // GameVM::pinstanceS
extern "C" void* DAT_1458cee98;              // ProcessLists::pinstanceS
extern "C" void* DAT_145a65b00;              // MultiActivateManager::pinstanceS
extern "C" unsigned char DAT_14378f2a0[];    // movementAvoidBoxManagerEventAdapter
extern "C" unsigned char DAT_14378f2a8[];    // pathManagerPositionPlayerEventAdapter
extern "C" unsigned char DAT_14378f2d0[];    // characterCollisionPlayerEventAdapter
extern "C" unsigned char DAT_14378f2f8[];    // sleepWaitMovementAdapter sink

void FUN_140d421c0()
{
    void* sink;

    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource, DAT_14378f2a0);
    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource, DAT_145aa4278);

    void* menuTopicManager = DAT_1458ceb30;
    if (menuTopicManager != nullptr)
        sink = &((EventSinkHolder8*)menuTopicManager)->eventSink;
    else
        sink = nullptr;
    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource, sink);

    void* tes = DAT_145aa4288;
    sink = tes != nullptr ? &((EventSinkHolder8*)tes)->eventSink : nullptr;
    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource, sink);

    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource, DAT_14378f2a8);
    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource, DAT_14378f2d0);
    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource, DAT_14378f2f8);

    void* gameVm = DAT_1458d3308;
    if (gameVm != nullptr)
        sink = &((EventSinkHolder20*)gameVm)->eventSink;
    else
        sink = nullptr;
    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource, sink);

    FUN_14073d4e0(&DAT_145aa4388->positionPlayerEventSource, DAT_1458cee98);

    sink = nullptr;
    void* multiActivateManager = DAT_145a65b00;
    if (multiActivateManager != nullptr)
        sink = &((EventSinkHolder8*)multiActivateManager)->eventSink;
    FUN_1402498d0(&DAT_145aa4388->pickRefUpdateEventSource, sink);
}
}   // namespace f4m_140d421c0

// @f4 0x140d42310
#pragma push_macro("CALLBACK")
namespace f4m_140d42310 {
struct HWND__;
struct HINSTANCE__;
struct HICON__;
typedef HWND__* HWND;
typedef HINSTANCE__* HINSTANCE;
typedef HICON__* HICON;
typedef int64_t (__stdcall* WNDPROC)(HWND, unsigned int, uint64_t, int64_t);
typedef int64_t LRESULT;
typedef unsigned int UINT;
typedef uint64_t WPARAM;
typedef int64_t LPARAM;
#define CALLBACK __stdcall

namespace BSGraphics
{
    struct RendererInitOSData
    {
        HWND hWnd;
        HINSTANCE hInstance;
        WNDPROC pWndProc;
        HICON hIcon;
        const char* pClassName;
        unsigned int uiAdapter;
        int bCreateSwapChainRenderTarget;
    };

    struct RendererInitReturn
    {
        HWND hwnd;
    };

    struct ApplicationWindowProperties
    {
        unsigned int uiWidth;
        unsigned int uiHeight;
        int iX;
        int iY;
        unsigned int uiRefreshRate;
        bool bFullScreen;
        bool bBorderless;
        bool bVSync;
        unsigned int uiPresentInterval;
    };

    class Renderer
    {
    public:
        bool bSkipNextPresent;
        void (*pClearRenderTargets)();
        void Init(const RendererInitOSData& arOSData, const ApplicationWindowProperties& arWindowProperties, RendererInitReturn& arReturn);
        void Begin(unsigned int auiFlags);
        void End();
    };
}

namespace BSShaderRenderTargets
{
    void Create();
}

LRESULT CALLBACK WinProc(HWND ahWnd, UINT auiMsg, WPARAM awParam, LPARAM alParam);
void DAT_140d40c10();
void FUN_141d0b390(BSGraphics::Renderer* apRenderer);
void FUN_141d0b3b0(BSGraphics::Renderer* apRenderer);

extern BSGraphics::Renderer DAT_1461e0900;
extern void (*DAT_143850ce8)();
extern HINSTANCE DAT_145aa4290;
extern const char* DAT_14378e400;
extern SettingT<INIPrefSettingCollection> DAT_14384fbf0;
extern SettingT<INIPrefSettingCollection> DAT_14384fc08;
extern SettingT<INISettingCollection> DAT_14384fc20;
extern SettingT<INISettingCollection> DAT_14384fc38;
extern SettingT<INIPrefSettingCollection> DAT_14384fc50;
extern SettingT<INIPrefSettingCollection> DAT_14384fc68;
extern SettingT<INIPrefSettingCollection> DAT_14384fcb0;

namespace
{
    // src: PC_PDB_2019 0x140d42310
    void Main_InitRenderer(BSGraphics::RendererInitReturn& arRet)
    {
        DAT_143850ce8 = BSShaderRenderTargets::Create;

        BSGraphics::RendererInitOSData osdata;
        osdata.hInstance = DAT_145aa4290;
        osdata.hIcon = NULL;
        osdata.pWndProc = WinProc;
        osdata.uiAdapter = 0;
        osdata.pClassName = DAT_14378e400;
        osdata.hWnd = NULL;
        osdata.bCreateSwapChainRenderTarget = 1;

        BSGraphics::ApplicationWindowProperties windowdata;
        windowdata.bFullScreen = DAT_14384fc50.uValue.b;
        windowdata.bBorderless = DAT_14384fc68.uValue.b;
        windowdata.bVSync = DAT_14384fcb0.uValue.u != 0;
        windowdata.uiWidth = DAT_14384fbf0.uValue.u;
        windowdata.uiHeight = DAT_14384fc08.uValue.u;
        windowdata.iX = DAT_14384fc20.uValue.i;
        windowdata.iY = DAT_14384fc38.uValue.i;
        windowdata.uiPresentInterval = DAT_14384fcb0.uValue.u;
        if (!windowdata.uiPresentInterval)
            windowdata.uiRefreshRate = 60;
        else
            windowdata.uiRefreshRate = 60 / windowdata.uiPresentInterval;

        memset(&arRet, 0, sizeof(arRet));
        FUN_141d0b390(&DAT_1461e0900);
        DAT_1461e0900.Init(osdata, windowdata, arRet);
        DAT_1461e0900.pClearRenderTargets = DAT_140d40c10;
        DAT_1461e0900.Begin(0);
        DAT_1461e0900.End();
        FUN_141d0b3b0(&DAT_1461e0900);
    }
}
}   // namespace f4m_140d42310
#pragma pop_macro("CALLBACK")

// @f4 0x140d42440
namespace f4m_140d42440 {
extern "C" void* FUN_14292ca40();
extern "C" void* FUN_14204b670();
extern "C" bool FUN_142042160(void* a, void* b);
extern "C" void FUN_1412ada10(void* self, const char* a, const char* b, void* callback, int warningType, bool flag);
extern "C" void* DAT_1458d0898;
extern "C" void* DAT_1458d0ae8;
extern "C" char DAT_145adbfa6;
extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142d3d6a8[];

extern "C" void FUN_140d42440()
{
    void* mgr = FUN_14292ca40();
    if (*reinterpret_cast<char*>(reinterpret_cast<uint8_t*>(mgr) + 0x671) == 0) {
        return;
    }
    void* rbx = DAT_1458d0898;
    void* rax = FUN_14204b670();
    if (FUN_142042160(rbx, rax)) {
        return;
    }
    if (DAT_145adbfa6 != 0) {
        return;
    }
    FUN_1412ada10(DAT_1458d0ae8, DAT_142c4bb83, DAT_142d3d6a8, nullptr, 0x14, true);
    void* mgr2 = FUN_14292ca40();
    *reinterpret_cast<char*>(reinterpret_cast<uint8_t*>(mgr2) + 0x671) = 0;
}
}   // namespace f4m_140d42440

// @f4 0x140d424d0
namespace f4m_140d424d0 {
extern unsigned char DAT_1461e0900[];
void FUN_141d14cb0(void*, int);
void FUN_141d6c790();

void FUN_140d424d0()
{
    FUN_141d14cb0(DAT_1461e0900, 0);
    FUN_141d6c790();
}
}   // namespace f4m_140d424d0

// @f4 0x140d42520
namespace f4m_140d42520 {
// Same code as 0x1400e33f0 (matched). Original name unknown.

extern void* DAT_145ac64f0;
void FUN_140d58ae0(void*, void*);

void FUN_140d42520(void* apArg1)
{
    FUN_140d58ae0(DAT_145ac64f0, apArg1);
}
}   // namespace f4m_140d42520

// @f4 0x140d42550
namespace f4m_140d42550 {
struct Manager_140d42550;
extern Manager_140d42550* DAT_145ac64f0;

void FUN_140d589f0(Manager_140d42550* manager, void* a, void* b, bool flag1, bool flag2);

void FUN_140d42550(void* self, void* a, void* b)
{
    FUN_140d589f0(DAT_145ac64f0, a, b, true, false);
}
}   // namespace f4m_140d42550

// @f4 0x140d42580
namespace f4m_140d42580 {
extern unsigned char* DAT_145ac64f0;

void FUN_140d589f0(unsigned char* object, void* source, void* destination, uint8_t flag, uint8_t extra);

void FUN_140d42580(void* source, void* destination)
{
    FUN_140d589f0(DAT_145ac64f0, source, destination, 1, 0);
}
}   // namespace f4m_140d42580

// @f4 0x140d425d0
namespace f4m_140d425d0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140d425d0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140d425d0

// @f4 0x140d42650
namespace f4m_140d42650 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d42650(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d42650

// @f4 0x140d426d0
namespace f4m_140d426d0 {
extern unsigned char* DAT_1458d08a0;
void FUN_1400f2d90(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d426d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_1400f2d90(DAT_1458d08a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d426d0

// @f4 0x140d42750
namespace f4m_140d42750 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d42750(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d42750

// @f4 0x140d427d0
namespace f4m_140d427d0 {
extern unsigned char* DAT_1458d08a8;
void FUN_1400f2bb0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d427d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_1400f2bb0(DAT_1458d08a8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d427d0

// @f4 0x140d42850
namespace f4m_140d42850 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d42850(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d42850

// @f4 0x140d428d0
namespace f4m_140d428d0 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d428d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d428d0

// @f4 0x140d42960
namespace f4m_140d42960 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d42960(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d42960

// @f4 0x140d429b0
namespace f4m_140d429b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d429b0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d429b0

// @f4 0x140d42a30
namespace f4m_140d42a30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d42a30(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d42a30

// @f4 0x140d42a50
namespace f4m_140d42a50 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d42a50(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d42a50

// @f4 0x140d42b60
namespace f4m_140d42b60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d42b60(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d42b60

// @f4 0x140d42bb0
namespace f4m_140d42bb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d42bb0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d42bb0

// @f4 0x140d42c30
namespace f4m_140d42c30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d42c30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d42c30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d42c30* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140d42c30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140d42c30(void* context, Entry140d42c30** item)
{
    EntryManager140d42c30* manager = DAT_1458cd0a0;
    Entry140d42c30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d42c30

// @f4 0x140d42c80
namespace f4m_140d42c80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d42c80(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d42c80

// @f4 0x140d42d00
namespace f4m_140d42d00 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d42d00 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d42d00 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d42d00* DAT_1458d08a8;
// Queue an entry on the manager's pending list.
void FUN_1400ee8d0(void* list, Entry140d42d00* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140d42d00(void* context, Entry140d42d00** item)
{
    EntryManager140d42d00* manager = DAT_1458d08a8;
    Entry140d42d00* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400ee8d0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d42d00

// @f4 0x140d42d50
namespace f4m_140d42d50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d42d50(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d42d50

// @f4 0x140d42dd0
namespace f4m_140d42dd0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140d42dd0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140d42dd0

// @f4 0x140d42df0
namespace f4m_140d42df0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_140d42df0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140d42df0

// @f4 0x140d42e20
namespace f4m_140d42e20 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140d42e20(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140d42e20

// @f4 0x140d42e40
namespace f4m_140d42e40 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* apManager, void* apArg);

bool FUN_140d42e40(void* apArg)
{
	FUN_140109b50(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140d42e40

// @f4 0x140d42e90
namespace f4m_140d42e90 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140d42e90(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140d42e90

// @f4 0x140d42ed0
namespace f4m_140d42ed0 {
void FUN_1400115b0(void* apArg1);

int FUN_140d42ed0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140d42ed0

// @f4 0x140d42f10
namespace f4m_140d42f10 {
struct Form_140d42f10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140d42f10
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140d42f10** form);

struct Functor_140d42f10
{
    const uint8_t* formType;
    Collector_140d42f10** collector;

    uint32_t operator()(Form_140d42f10** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140d42f10(Functor_140d42f10* self, Form_140d42f10** form)
{
    return (*self)(form);
}
}   // namespace f4m_140d42f10

// @f4 0x140d42f40
namespace f4m_140d42f40 {
// src: PC_PDB_2019 0x140d42f40

class Actor;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// A plain pair.  src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a pair built in place from aP0, aP1; returns its index, or -1.  src: PC_PDB_2019 0x140d42f40
template <>
template <>
unsigned int BSTArray<BSTTuple<float, BSPointerHandle<Actor> >, BSTArrayHeapAllocator>::Add<float, BSPointerHandle<Actor> >(float aP0, BSPointerHandle<Actor> aP1)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSTTuple<float, BSPointerHandle<Actor> >));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<float, BSPointerHandle<Actor> >(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace f4m_140d42f40

// @f4 0x140d42fb0
namespace f4m_140d42fb0 {
struct Arg2;
struct Result0;
struct Object;

struct Arg2
{
	unsigned int u0;
};

struct Result0
{
	float f0;
	unsigned int u4;
};

struct Object
{
	char pad00[0x38];
	unsigned int u38;
};

Result0* FUN_140d52eb0();

unsigned int FUN_140d42fb0(Object* apThis, float afArg1, Arg2* apArg2)
{
	Result0* r0 = FUN_140d52eb0();
	Result0* v0 = r0;
	if (v0)
	{
	unsigned int v1 = apArg2->u0;
	v0->f0 = afArg1;
	v0->u4 = v1;
	}
	return apThis->u38 - 1;
}
}   // namespace f4m_140d42fb0

// @f4 0x140d42ff0
namespace f4m_140d42ff0 {
template <class T>
class BSTPoint2Base
{
public:
    T x;
    T y;
};

template <class T>
class BSTPointDefaultOps
{
};

template <class T, class Ops>
class BSTPoint2 : public BSTPoint2Base<T>, public Ops
{
public:
    bool operator==(const BSTPoint2& arOther) const { return this->x == arOther.x && this->y == arOther.y; }
};

class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pScrapHeap;      // 0x00
    void* pBuffer;              // 0x08
    uint32_t uiBufferSize;      // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem);
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return ((T*)this->pBuffer)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return ((const T*)this->pBuffer)[auiIndex]; }
    unsigned int Find(const T& arItem, unsigned int auiStart = 0) const
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = auiStart; i < size && uiIndex == (unsigned int)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

typedef BSTPoint2<int, BSTPointDefaultOps<int> > BSTPoint2Int;

// src: PC_PDB_2019 0x140d42ff0
template <>
unsigned int AddUnique<BSTPoint2Int, BSScrapArrayAllocator>(BSTArray<BSTPoint2Int, BSScrapArrayAllocator>& arArray, const BSTPoint2Int& arValue)
{
    unsigned int uiIndex = arArray.Find(arValue);
    if (uiIndex == (unsigned int)-1)
        uiIndex = arArray.Add(arValue);
    return uiIndex;
}
}   // namespace f4m_140d42ff0
