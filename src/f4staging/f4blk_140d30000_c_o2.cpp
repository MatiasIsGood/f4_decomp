// src/f4staging/f4blk_140d30000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x140d3c120
namespace f4m_140d3c120 {
// FUN_140d3c120: 201 bytes.
// src: reasoned name (unknown; placeholder accepted, flagged Q9)

extern "C" {
float FUN_14124d1e0(void* self);
unsigned char FUN_1420422c0(void* self);
unsigned char FUN_1420422e0(void* self);
void FUN_1427ae2f0(void* self, void* arg);
void FUN_1427d70e0(float value);
unsigned char FUN_142809e30();
void FUN_1428201f0(void* self, float value, unsigned char flag, void* ptr, unsigned char stackFlag);

extern void* DAT_1458ceb28;
extern void* DAT_1458e2a30;
extern void* DAT_145aa4358;
extern void* DAT_145aa4388;
extern unsigned char DAT_14378e4f8;
extern void* DAT_1458d0898;
extern unsigned char DAT_145aa42ac;
extern unsigned char DAT_145aa4267;
extern void* DAT_1458d0aa8;
}

extern "C" void FUN_140d3c120() {
    float value = FUN_14124d1e0(DAT_1458ceb28);

    if (*(int*)((char*)DAT_1458e2a30 + 0x40) != 1) {
        FUN_1428201f0(DAT_145aa4358, value, 0, (void*)0, 1);
        FUN_1427d70e0(value);
    }

    if (!FUN_142809e30()) goto done;
    {
        void* obj = DAT_145aa4388;
        if (!obj) goto done;
        void** vtable = *(void***)obj;
        void* result = ((void* (*)(void*))vtable[0x460 / 8])(obj);
        if (!result) goto done;

        if (DAT_14378e4f8 == 0) goto L83;
        if (FUN_1420422c0(DAT_1458d0898)) goto L8c;
    L83:
        if (DAT_145aa42ac == 0) goto L95;
    L8c:
        if (DAT_145aa4267 != 0) goto done;
    L95:
        if (FUN_1420422e0(DAT_1458d0898)) goto done;
        FUN_1427ae2f0(DAT_1458d0aa8, *(void**)((char*)DAT_145aa4358 + 0x140));
    }

done:
    return;
}
}   // namespace f4m_140d3c120

// @f4 0x140d3c1f0
namespace f4m_140d3c1f0 {
void* FUN_141ac9a70();
void FUN_141aca9c0(void*, int, int);

void FUN_140d3c1f0(uint8_t value)
{
    if (value != 0) {
        FUN_141aca9c0(FUN_141ac9a70(), 0, 1000);
    }
}
}   // namespace f4m_140d3c1f0

// @f4 0x140d3c220
namespace f4m_140d3c220 {
struct DoBeforeNewOrLoadCompletedEvent
{
	uint8_t unk00;
};

template <class E>
class BSTEventSource
{
public:
	void Notify(const E& arEvent);
};

namespace BSTGlobalEvent
{
	template <class E>
	class EventSource
	{
	public:
		EventSource* FUN_140a56e00(void* apGlobalEventSink);  // constructor
		uint64_t unk00;
		uint64_t unk08;
		BSTEventSource<E> source;  // 10
	};
}

extern bool DAT_145aa425e;  // started flag
struct SkyHolder { uint64_t unk00; void* pRoot; };
extern SkyHolder* DAT_145aa4250;

class TES
{
public:
	void PreloadAddonNodes();
	void PreloadDefaultModels();
	void PreloadForms();
};
extern TES* DAT_145aa4288;

class ProcessLists
{
public:
	void ChangeProcessLevelTempList();
	void ProcessInitPackageLocationsQueue();
};
extern ProcessLists* DAT_1458cee98;

class GameVM
{
public:
	void FinalizeScriptLoad();
};
extern GameVM* DAT_1458d3308;

class Actor
{
public:
	virtual void Unk000();
	virtual void Unk001();
	virtual void Unk002();
	virtual void Unk003();
	virtual void Unk004();
	virtual void Unk005();
	virtual void Unk006();
	virtual void Unk007();
	virtual void Unk008();
	virtual void Unk009();
	virtual void Unk00A();
	virtual void Unk00B();
	virtual void Unk00C();
	virtual void Unk00D();
	virtual void Unk00E();
	virtual void Unk00F();
	virtual void Unk010();
	virtual void Unk011();
	virtual void Unk012();
	virtual void Unk013();
	virtual void Unk014();
	virtual void Unk015();
	virtual void Unk016();
	virtual void Unk017();
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
	virtual void Unk040();
	virtual void Unk041();
	virtual void Unk042();
	virtual void Unk043();
	virtual void Unk044();
	virtual void Unk045();
	virtual void Unk046();
	virtual void Unk047();
	virtual void Unk048();
	virtual void Unk049();
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
	virtual void Unk050();
	virtual void Unk051();
	virtual void Unk052();
	virtual void Unk053();
	virtual void Unk054();
	virtual void Unk055();
	virtual void Unk056();
	virtual void Unk057();
	virtual void Unk058();
	virtual void Unk059();
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
	virtual void Unk060();
	virtual void Unk061();
	virtual void Unk062();
	virtual void Unk063();
	virtual void Unk064();
	virtual void Unk065();
	virtual void Unk066();
	virtual void Unk067();
	virtual void Unk068();
	virtual void Unk069();
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
	virtual void Unk070();
	virtual void Unk071();
	virtual void Unk072();
	virtual void Unk073();
	virtual void Unk074();
	virtual void Unk075();
	virtual void Unk076();
	virtual void Unk077();
	virtual void Unk078();
	virtual void Unk079();
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
	virtual void Unk080();
	virtual void Unk081();
	virtual void Unk082();
	virtual void Unk083();
	virtual void Unk084();
	virtual void Unk085();
	virtual void Unk086();
	virtual void Unk087();
	virtual void Unk088();
	virtual void Unk089();
	virtual void Unk08A();
	virtual void Unk08B();
	virtual void Unk08C();
	virtual void Unk08D();
	virtual void Unk08E();
	virtual void Unk08F();
	virtual void Unk090();
	virtual void Unk091();
	virtual void Unk092();
	virtual void Unk093();
	virtual void Unk094();
	virtual void Unk095();
	virtual void Unk096();
	virtual void Unk097();
	virtual void Unk098();
	virtual void Unk099();
	virtual void Unk09A();
	virtual void Unk09B();
	virtual void Unk09C();
	virtual void Unk09D();
	virtual void Unk09E();
	virtual void Unk09F();
	virtual void Unk0A0();
	virtual void Unk0A1();
	virtual void Unk0A2();
	virtual void Unk0A3();
	virtual void Unk0A4();
	virtual void Unk0A5();
	virtual void Unk0A6();
	virtual void Unk0A7();
	virtual void Unk0A8();
	virtual void Unk0A9();
	virtual void Unk0AA();
	virtual void Unk0AB();
	virtual void Unk0AC();
	virtual void Unk0AD();
	virtual void Unk0AE();
	virtual void Unk0AF();
	virtual void Unk0B0();
	virtual void Unk0B1();
	virtual void Unk0B2();
	virtual void Unk0B3();
	virtual void Unk0B4();
	virtual void Unk0B5();
	virtual void Unk0B6();
	virtual void Unk0B7();
	virtual void Unk0B8();
	virtual void Unk0B9();
	virtual void Unk0BA();
	virtual void Unk0BB();
	virtual void Unk0BC();
	virtual void Unk0BD();
	virtual void Unk0BE();
	virtual void Unk0BF();
	virtual void Unk0C0();
	virtual void Unk0C1();
	virtual void Unk0C2();
	virtual void Unk0C3();
	virtual void Unk0C4();
	virtual void Unk0C5();
	virtual void Unk0C6();
	virtual void Unk0C7();
	virtual void Unk0C8();
	virtual void Unk0C9();
	virtual void Unk0CA();
	virtual void Unk0CB();
	virtual void Unk0CC();
	virtual void Unk0CD();
	virtual void Unk0CE();
	virtual void Unk0CF();
	virtual void Unk0D0();
	virtual void Unk0D1();
	virtual void Unk0D2();
	virtual void Unk0D3();
	virtual void Unk0D4();
	virtual void Unk0D5();
	virtual void Unk0D6();
	virtual void Unk0D7();
	virtual void Unk0D8();
	virtual void Unk0D9();
	virtual void Unk0DA();
	virtual void Unk0DB();
	virtual void Unk0DC();
	virtual void Unk0DD();
	virtual void Unk0DE();
	virtual void Unk0DF();
	virtual void Unk0E0();
	virtual void Unk0E1();
	virtual void Unk0E2();
	virtual void Unk0E3();
	virtual void Unk0E4();
	virtual void Unk0E5();
	virtual void Unk0E6();
	virtual void Unk0E7();
	virtual void Unk0E8();
	virtual void Unk0E9();
	virtual void Unk0EA();
	virtual void Unk0EB();
	virtual void Unk0EC();
	virtual void Unk0ED();
	virtual void Unk0EE();
	virtual void Unk0EF();
	virtual void Unk0F0();
	virtual void Unk0F1();
	virtual void Unk0F2();
	virtual void Unk0F3();
	virtual void Unk0F4();
	virtual void Unk0F5();
	virtual void Unk0F6();
	virtual void Unk0F7();
	virtual void Unk0F8();
	virtual void Unk0F9();
	virtual void Unk0FA();
	virtual void Unk0FB();
	virtual void Unk0FC();
	virtual void Unk0FD();
	virtual void Unk0FE();
	virtual void Unk0FF();
	virtual void Unk100();
	virtual void Unk101();
	virtual void Unk102();
	virtual void Unk103();
	virtual void Unk104();
	virtual void Unk105();
	virtual void Unk106();
	virtual void Unk107();
	virtual void Unk108();
	virtual void Unk109();
	virtual void Unk10A();
	virtual void Unk10B();
	virtual void Unk10C();
	virtual void FUN_869();  // 868
	void CastPermanentMagic(bool abForce, bool abRemoveOld);
};

class PlayerCharacter : public Actor
{
public:

	void ApplyDifficultyForNewGame();
};
extern PlayerCharacter* DAT_145aa4388;

extern BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>* DAT_145a642f8;
extern char DAT_145a64400[];
extern char* DAT_1458cec18;

void FUN_140d53d10();

class Main
{
public:
	static void InitSky();
	static void DoBeforeNewOrLoad();
};

// src: PC_PDB_2019 0x140d3c220
void Main::DoBeforeNewOrLoad()
{
	if (DAT_145aa425e)
		return;
	DAT_145aa425e = true;
	FUN_140d53d10();
	if (!DAT_145aa4250 || !DAT_145aa4250->pRoot)
		InitSky();
	DAT_145aa4288->PreloadAddonNodes();
	DAT_145aa4288->PreloadDefaultModels();
	DAT_145aa4288->PreloadForms();
	DAT_1458cee98->ChangeProcessLevelTempList();
	DAT_1458cee98->ProcessInitPackageLocationsQueue();
	DAT_1458d3308->FinalizeScriptLoad();
	DAT_145aa4388->CastPermanentMagic(true, true);
	DAT_145aa4388->FUN_869();
	DAT_145aa4388->ApplyDifficultyForNewGame();
	DoBeforeNewOrLoadCompletedEvent kEvent = {};
	if (!DAT_145a642f8)
		DAT_145a642f8 = reinterpret_cast<BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>*>(DAT_145a64400)->FUN_140a56e00(DAT_1458cec18 + 0x10);
	DAT_145a642f8->source.Notify(kEvent);
}
}   // namespace f4m_140d3c220

// @f4 0x140d3c320
namespace f4m_140d3c320 {
void FUN_140d53350();

void FUN_140d3c320(void)
{
    FUN_140d53350();
    return;
}
}   // namespace f4m_140d3c320

// @f4 0x140d3c330
namespace f4m_140d3c330 {
extern "C" void* DAT_145aa42a0;
extern "C" void* DAT_142c172a8;
extern "C" void FUN_141b15b20(void* self);

extern "C" bool FUN_140d3c330()
{
    bool result = false;
    void* obj = DAT_145aa42a0;
    if (obj != nullptr) {
        typedef uint32_t(__stdcall* WaitFn)(void*, uint32_t);
        uint32_t r = reinterpret_cast<WaitFn>(DAT_142c172a8)(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x50), 0);
        if (r == 0) {
            FUN_141b15b20(DAT_145aa42a0);
        } else {
            result = true;
        }
    }
    return !result;
}
}   // namespace f4m_140d3c330

// @f4 0x140d3c5a0
namespace f4m_140d3c5a0 {
struct DebugOutput_140d3c5a0 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint32_t unk20;      
    uint8_t unk24;       
    uint8_t unk25;       
    uint8_t unk26;       
    uint8_t enabled;     
};

struct DebugHolder_140d3c5a0 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    uint32_t unk30;      
    uint8_t unk34;       
    uint8_t flag35;      
};

extern uint8_t DAT_14378e618;
extern uint8_t DAT_14378e630;
extern DebugHolder_140d3c5a0* DAT_145a5f668;
extern void* DAT_1458d0ad8;
extern uint64_t DAT_145b5b6c0;
extern uint64_t DAT_145b5b6b0;
extern void* DAT_1459da218;

void FUN_141b2c020(DebugHolder_140d3c5a0* holder);
void FUN_141b268c0();
void FUN_1412a7e40(void* context);
void FUN_1412a7c50(void* context);
void FUN_141b13a80(uint64_t* counter);
uint64_t FUN_141b1a1a0(uint64_t* counter);
void FUN_141b138d0(uint64_t* counter, uint64_t value);
void FUN_141b13ad0(uint64_t* counter);
void FUN_140f43620(void* target);
void FUN_140f435a0(void* target);

void FUN_140d3c5a0(DebugOutput_140d3c5a0* output, uint8_t value)
{
    uint8_t enable = DAT_14378e618 != 0 ? 1 : value;

    if (DAT_145a5f668 != 0) {
        DAT_145a5f668->flag35 = enable;
        FUN_141b2c020(DAT_145a5f668);
    }
    FUN_141b268c0();

    if (DAT_14378e630 != 0 && IsDebuggerPresent() != 1) {
        if (enable)
            FUN_1412a7e40(DAT_1458d0ad8);
        else
            FUN_1412a7c50(DAT_1458d0ad8);
    }

    if (enable) {
        FUN_141b13a80(&DAT_145b5b6c0);
        uint64_t now = FUN_141b1a1a0(&DAT_145b5b6c0);
        uint64_t elapsed = now - DAT_145b5b6c0;
        FUN_141b138d0(&DAT_145b5b6c0, elapsed * 1000 / DAT_145b5b6b0);
        if (DAT_1459da218 != 0)
            FUN_140f43620(DAT_1459da218);
    } else {
        if (DAT_1459da218 != 0)
            FUN_140f435a0(DAT_1459da218);
        FUN_141b13ad0(&DAT_145b5b6c0);
    }

    output->enabled = enable;
}
}   // namespace f4m_140d3c5a0

// @f4 0x140d3c6b0
namespace f4m_140d3c6b0 {
extern "C" void* DAT_145aa4358;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* FUN_140d3c6b0() { return ((Obj*)DAT_145aa4358)->m_v; }
}   // namespace f4m_140d3c6b0

// @f4 0x140d3c6d0
namespace f4m_140d3c6d0 {
extern "C" void* DAT_145aa4360;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* FUN_140d3c6d0() { return ((Obj*)DAT_145aa4360)->m_v; }
}   // namespace f4m_140d3c6d0

// @f4 0x140d3c6f0
namespace f4m_140d3c6f0 {
extern "C" void* DAT_145aa4368;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* FUN_140d3c6f0() { return ((Obj*)DAT_145aa4368)->m_v; }
}   // namespace f4m_140d3c6f0

// @f4 0x140d3c710
namespace f4m_140d3c710 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* DAT_145aa4360;

void FUN_140d3c710()
{
	RefCounted* pObject = DAT_145aa4360;
	if (pObject)
	{
		DAT_145aa4360 = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140d3c710

// @f4 0x140d3c740
namespace f4m_140d3c740 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* DAT_145aa4368;

void FUN_140d3c740()
{
	RefCounted* pObject = DAT_145aa4368;
	if (pObject)
	{
		DAT_145aa4368 = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140d3c740

// @f4 0x140d3c770
namespace f4m_140d3c770 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t a, bool b);
extern "C" void* FUN_140d55d60(void* self, const char* name, bool a, uint32_t b);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_145aa4360;
extern "C" const char DAT_142d3d708[];

struct RefCounted_140d3c770 {
    void** vtbl;
    volatile long refCount;
};

extern "C" void FUN_140d3c770()
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* obj = static_cast<void*>(FUN_141b0efd0(&DAT_1438cc980, 0x170, 0x10, true));
    if (obj != nullptr) {
        obj = FUN_140d55d60(obj, DAT_142d3d708, true, 0);
    }
    void* old = DAT_145aa4360;
    if (old != obj) {
        if (obj != nullptr) {
            _InterlockedIncrement(&static_cast<RefCounted_140d3c770*>(obj)->refCount);
        }
        DAT_145aa4360 = obj;
        if (old != nullptr) {
            RefCounted_140d3c770* rc = static_cast<RefCounted_140d3c770*>(old);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = rc->vtbl;
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace f4m_140d3c770

// @f4 0x140d3c810
#pragma push_macro("MemoryManager_140d3c810")
#pragma push_macro("SceneGraph_140d3c810")
namespace f4m_140d3c810 {
// addr: 0x140d3c810
// src: reasoned from PC_PDB_2019 0x140d3c810

#define MemoryManager_140d3c810 MemoryManager
#define SceneGraph_140d3c810 SceneGraph

class NiCamera;

class MemoryManager_140d3c810
{
public:
    static MemoryManager_140d3c810& GetSingleton();
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_140d3c810 DAT_1438cc980;

inline MemoryManager_140d3c810& MemoryManager_140d3c810::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class NiRefObject_140d3c810
{
public:
    virtual ~NiRefObject_140d3c810();
    virtual void DeleteThis();
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        long l = _InterlockedDecrement(&refCount);
        if (l == 0)
            DeleteThis();
    }
    long refCount;
};

class SceneGraph_140d3c810 : public NiRefObject_140d3c810
{
public:
    static void* operator new(size_t auiSize)
    {
        return MemoryManager_140d3c810::GetSingleton().Allocate(auiSize, 0x10, true);
    }
    SceneGraph_140d3c810(const char* apName, bool abCreate, NiCamera* apCamera) throw();
    uint8_t unk[0x170 - 0x10];
};

class SceneGraphPtr_140d3c810
{
public:
    SceneGraphPtr_140d3c810& operator=(SceneGraph_140d3c810* apObject)
    {
        SceneGraph_140d3c810* old = pObject;
        if (old != apObject)
        {
            if (apObject)
                apObject->IncRef();
            pObject = apObject;
            if (old)
                old->DecRef();
        }
        return *this;
    }
    SceneGraph_140d3c810* pObject;
};

extern SceneGraphPtr_140d3c810 DAT_145aa4368;

void FUN_140d3c810()
{
    DAT_145aa4368 = new SceneGraph_140d3c810("3DMenu", false, 0);
}
}   // namespace f4m_140d3c810
#pragma pop_macro("MemoryManager_140d3c810")
#pragma pop_macro("SceneGraph_140d3c810")

// @f4 0x140d3c8b0
namespace f4m_140d3c8b0 {
extern void* DAT_142c4a948;
extern void* DAT_145aa43a0;
extern uint32_t DAT_145aa43a8;
extern uint8_t DAT_145aa43b0;
extern uint32_t __fastcall FUN_141b10d80(void* pBase, void* pFunctor, uint32_t capacity, uint32_t elemSize);

struct Functor_140d3c8b0 {
    void* m_o0;
    void* m_o8;
};

struct RefObj_140d3c8b0 {
    uint8_t m_o0[0x28];
    long m_o28;
};

void __fastcall FUN_140d3c8b0(RefObj_140d3c8b0* pItem) {
    Functor_140d3c8b0 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = &DAT_145aa43a0;
    uint32_t idx = FUN_141b10d80(&DAT_145aa43b0, &functor, DAT_145aa43a8, 8);
    if (idx != 0xFFFFFFFF) {
        RefObj_140d3c8b0** pDst = (RefObj_140d3c8b0**)DAT_145aa43a0 + idx;
        if (pDst) {
            *pDst = pItem;
            if (pItem) {
                _InterlockedIncrement(&pItem->m_o28);
            }
        }
    }
}
}   // namespace f4m_140d3c8b0

// @f4 0x140d3c920
namespace f4m_140d3c920 {
// addr: 0x140d3c920
// src: public symbol name, PC_PDB_2019 0x140d3c920
// Main::UpdateComplexCount

struct WatchData_140d3c920
{
    uint8_t pad[0x44];
    uint8_t ucType;     // 44
};

class TESObjectREFR_140d3c920
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void* Unk140();     // 140

    uint8_t pad08[0xb8 - 0x08];
    WatchData_140d3c920* pData;     // b8
    uint8_t padC0[0x10a - 0xc0];
    uint8_t ucFlag;                 // 10a
};

class NiPointer_140d3c920
{
public:
    TESObjectREFR_140d3c920* m_pObject;
};

class RefArray_140d3c920
{
public:
    class iterator_140d3c920
    {
    public:
        iterator_140d3c920(RefArray_140d3c920& arArray, uint32_t auiIndex) : pItem(arArray.uiSize == 0 ? 0 : arArray.pData + auiIndex) {}
        ~iterator_140d3c920() {}

        bool operator!=(const iterator_140d3c920& arRHS) const { return pItem != arRHS.pItem; }
        iterator_140d3c920& operator++() { ++pItem; return *this; }
        NiPointer_140d3c920* operator->() const { return pItem; }

        NiPointer_140d3c920* pItem;
    };

    // BSTArray::Remove
    void FUN_1403dc690(uint32_t auiIndex, uint32_t auiCount);

    NiPointer_140d3c920* pData;     // 00
    uint32_t uiCapacity;            // 08
    uint32_t uiPad0C;               // 0c
    uint32_t uiSize;                // 10
};

extern "C" RefArray_140d3c920 DAT_145aa43a0;
extern "C" uint32_t DAT_145aa4258;

class Main_140d3c920
{
public:
    static void FUN_140d3c920();
};

void Main_140d3c920::FUN_140d3c920()
{
    DAT_145aa4258 = 0;
    RefArray_140d3c920::iterator_140d3c920 iter(DAT_145aa43a0, 0);
    while (true && iter != RefArray_140d3c920::iterator_140d3c920(DAT_145aa43a0, DAT_145aa43a0.uiSize))
    {
        TESObjectREFR_140d3c920* pRef = iter->m_pObject;
        if (pRef && (pRef->Unk140() || iter->m_pObject->ucFlag == 1) && iter->m_pObject->pData)
        {
            if (iter->m_pObject->pData->ucType == 8)
                ++DAT_145aa4258;
            ++iter;
        }
        else
        {
            uint32_t uiIndex = (uint32_t)(iter.pItem - DAT_145aa43a0.pData);
            DAT_145aa43a0.FUN_1403dc690(uiIndex, 1);
            iter = RefArray_140d3c920::iterator_140d3c920(DAT_145aa43a0, uiIndex);
        }
    }
}
}   // namespace f4m_140d3c920

// @f4 0x140d3ca30
namespace f4m_140d3ca30 {
char* FUN_142857740(void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140d3ca30(void* arg0)
{
    char* result1 = FUN_142857740(arg0);
    char* value2 = *reinterpret_cast<char**>((result1 + 0x150));
    char* value3 = *reinterpret_cast<char**>((value2 + 0x30));
    return value3;
}
}   // namespace f4m_140d3ca30

// @f4 0x140d3ca50
namespace f4m_140d3ca50 {
struct UnkStruct_14006b1f0 {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk150;
};

extern "C" UnkStruct_14006b1f0* FUN_142857740();

extern "C" uint64_t FUN_140d3ca50()
{
    UnkStruct_14006b1f0* ptr = FUN_142857740();
    return ptr->unk150;
}
}   // namespace f4m_140d3ca50

// @f4 0x140d3ca70
namespace f4m_140d3ca70 {
class NiRTTI;

extern NiRTTI DAT_145fff0b8;
extern NiRTTI DAT_146098dd0;

struct PortalSide {
    uint8_t pad000[0x130];
    const void* frontRoom;
    const void* backRoom;

    const void* GetFrontRoom() const { return frontRoom; }
    const void* GetBackRoom() const { return backRoom; }
};

class NiNode {
public:
    virtual ~NiNode();
    virtual void Unk08();
    virtual const NiRTTI* GetRTTI() const;

    uint8_t pad008[0x150];
    PortalSide* portal;
};

class BSCompoundFrustum;

class BSPortalGraphEntry {
    friend class Main;

protected:
    BSCompoundFrustum* GetVisibilityFromMap(const void* apKey) const;
};

struct ShadowSceneNode {
    uint8_t pad000[0x150];
    BSPortalGraphEntry* portalGraphEntry;
};

ShadowSceneNode* FUN_142857740();

class Main {
public:
    bool IsRoomVisible(NiNode* apRoom);
};

// src: PC_PDB_2019 0x140d3ca70
bool Main::IsRoomVisible(NiNode* apRoom) {
    bool visible = true;
    if (apRoom && (apRoom->GetRTTI() == &DAT_145fff0b8 || apRoom->GetRTTI() == &DAT_146098dd0)) {
        BSPortalGraphEntry* entry = FUN_142857740()->portalGraphEntry;
        if (entry) {
            visible = entry->GetVisibilityFromMap(apRoom) != 0;
            if (!visible && apRoom->GetRTTI() == &DAT_146098dd0) {
                visible = entry->GetVisibilityFromMap(apRoom->portal->GetFrontRoom()) != 0 ||
                          entry->GetVisibilityFromMap(apRoom->portal->GetBackRoom()) != 0;
            }
        }
    }
    return visible;
}
}   // namespace f4m_140d3ca70

// @f4 0x140d3cb80
namespace f4m_140d3cb80 {
// Does nothing (an empty override or callback).
void FUN_140d3cb80()
{
}
}   // namespace f4m_140d3cb80

// @f4 0x140d3cb90
namespace f4m_140d3cb90 {
// Does nothing (an empty override or callback).
void FUN_140d3cb90()
{
}
}   // namespace f4m_140d3cb90

// @f4 0x140d3cba0
namespace f4m_140d3cba0 {
// Does nothing (an empty override or callback).
void FUN_140d3cba0()
{
}
}   // namespace f4m_140d3cba0

// @f4 0x140d3cbb0
namespace f4m_140d3cbb0 {
class Main;

int FUN_140d3cbb0(const Main*)
{
    return 0;
}
}   // namespace f4m_140d3cbb0

// @f4 0x140d3cbc0
namespace f4m_140d3cbc0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
void FUN_140d3cbc0(UnknownRecord* record, int value)
{
    record->unk20 = value;
}
}   // namespace f4m_140d3cbc0

// @f4 0x140d3cbd0
namespace f4m_140d3cbd0 {
// Does nothing (an empty override or callback).
void FUN_140d3cbd0()
{
}
}   // namespace f4m_140d3cbd0

// @f4 0x140d3ce10
namespace f4m_140d3ce10 {
struct ServiceStorage;
struct Service;

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce04;
extern uint32_t DAT_146541f74;
extern uint32_t DAT_146541f70;
extern ServiceStorage DAT_145aa5010;
extern Service* DAT_1458de410;
Service* FUN_142110430(ServiceStorage* storage);
extern ServiceStorage DAT_145aa48d0;
extern Service* DAT_145aa46f8;
Service* FUN_140d45490(ServiceStorage* storage);
extern ServiceStorage DAT_145abc160;
extern Service* DAT_1459da118;
Service* FUN_140d45750(ServiceStorage* storage);
extern ServiceStorage DAT_145aa4740;
extern Service* DAT_145a5f668;
Service* FUN_141b2bd10(ServiceStorage* storage);
extern ServiceStorage DAT_145abc350;
extern Service* DAT_1458d0ad8;
Service* FUN_1412a7af0(ServiceStorage* storage);
extern ServiceStorage DAT_145abc080;
extern Service* DAT_145a59238;
Service* FUN_1409e5f40(ServiceStorage* storage);
extern ServiceStorage DAT_145abd720;
extern Service* DAT_145aa4730;
Service* FUN_1412b5fd0(ServiceStorage* storage);
extern ServiceStorage DAT_145abd840;
extern Service* DAT_145a73648;
Service* FUN_1412b8240(ServiceStorage* storage);
extern ServiceStorage DAT_145abc110;
extern Service* DAT_145a5f890;
Service* FUN_1409e5950(ServiceStorage* storage);
extern ServiceStorage DAT_145abc140;
extern Service* DAT_145a600f0;
Service* FUN_140a01d00(ServiceStorage* storage);
extern ServiceStorage DAT_145abc260;
extern Service* DAT_145a60168;
Service* FUN_140a02df0(ServiceStorage* storage);
extern ServiceStorage DAT_145abc3e0;
extern Service* DAT_145a5fc90;
Service* FUN_14126f2c0(ServiceStorage* storage);
extern ServiceStorage DAT_145abc6b0;
extern Service* DAT_145a67e60;
Service* FUN_140b81da0(ServiceStorage* storage);
extern ServiceStorage DAT_145abc790;
extern Service* DAT_1458d0af0;
Service* FUN_140c05b80(ServiceStorage* storage);
extern ServiceStorage DAT_145aa5050;
extern Service* DAT_145a67210;
Service* FUN_142113b00(ServiceStorage* storage);
extern ServiceStorage DAT_145abc740;
extern Service* DAT_1458d0ae8;
Service* FUN_1412ad040(ServiceStorage* storage);
extern ServiceStorage DAT_145abc1b0;
extern Service* DAT_145a62f40;
Service* FUN_140a50d30(ServiceStorage* storage);
extern ServiceStorage DAT_145abc6e0;
extern Service* DAT_145a675a0;
Service* FUN_140d45920(ServiceStorage* storage);
extern ServiceStorage DAT_145abbd70;
extern Service* DAT_1459da218;
Service* FUN_140f42370(ServiceStorage* storage);
extern ServiceStorage DAT_145abd4e0;
extern Service* DAT_1459d9dd0;
Service* FUN_140c1ed60(ServiceStorage* storage);
extern ServiceStorage DAT_145aa5250;
extern Service* DAT_145aa4708;
Service* FUN_14289a860(ServiceStorage* storage);
extern ServiceStorage DAT_145abd870;
extern Service* DAT_1459da208;
Service* FUN_140d45ed0(ServiceStorage* storage);
extern ServiceStorage DAT_145ab37e0;
extern Service* DAT_145a65b00;
Service* FUN_140b7a8a0(ServiceStorage* storage);

struct CompositeService {
    uintptr_t unknown;
    uint8_t first[16];
    uint8_t second[8];
    uint32_t setting;
    uint32_t reserved;
    uint8_t last[8];
};
extern CompositeService DAT_145abd6d0;
extern CompositeService* DAT_1458d0ae0;

struct EmptyService {
    uintptr_t unknown;
    void* entry;
    uint32_t size;
    uint32_t reserved;
    bool active;
};
extern EmptyService DAT_145abc3c0;
extern EmptyService* DAT_1458e0ae0;
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
void FUN_140d44f70(void*);
void FUN_142114aa0();
void FUN_140ae57c0();
void FUN_1412b6330(Service*);
void FUN_14125be60();
void FUN_142113c20(Service*, unsigned, unsigned, unsigned, unsigned);

class SavedThreadContext {
public:
    explicit SavedThreadContext(uint32_t context) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }
    void Restore() const { DAT_146a8c9c0 = previous; }
private:
    uint32_t previous;
};

// src: initializes singleton services backed by static storage under a temporary thread context.
void InitializeStaticServices() {
    SavedThreadContext context(0x42);
    FUN_142114aa0();
    if (!DAT_1458de410)
        DAT_1458de410 = FUN_142110430(&DAT_145aa5010);
    FUN_140ae57c0();
    if (!DAT_145aa46f8)
        DAT_145aa46f8 = FUN_140d45490(&DAT_145aa48d0);
    if (!DAT_1459da118)
        DAT_1459da118 = FUN_140d45750(&DAT_145abc160);
    if (!DAT_145a5f668)
        DAT_145a5f668 = FUN_141b2bd10(&DAT_145aa4740);
    if (!DAT_1458d0ad8)
        DAT_1458d0ad8 = FUN_1412a7af0(&DAT_145abc350);
    if (!DAT_145a59238)
        DAT_145a59238 = FUN_1409e5f40(&DAT_145abc080);
    if (!DAT_145aa4730)
        DAT_145aa4730 = FUN_1412b5fd0(&DAT_145abd720);
    FUN_1412b6330(DAT_145aa4730);
    if (!DAT_145a73648)
        DAT_145a73648 = FUN_1412b8240(&DAT_145abd840);
    if (!DAT_145a5f890)
        DAT_145a5f890 = FUN_1409e5950(&DAT_145abc110);
    if (!DAT_145a600f0)
        DAT_145a600f0 = FUN_140a01d00(&DAT_145abc140);
    if (!DAT_145a60168)
        DAT_145a60168 = FUN_140a02df0(&DAT_145abc260);
    if (!DAT_145a5fc90)
        DAT_145a5fc90 = FUN_14126f2c0(&DAT_145abc3e0);
    if (!DAT_145a67e60)
        DAT_145a67e60 = FUN_140b81da0(&DAT_145abc6b0);
    if (!DAT_1458d0af0)
        DAT_1458d0af0 = FUN_140c05b80(&DAT_145abc790);
    if (!DAT_145a67210)
        DAT_145a67210 = FUN_142113b00(&DAT_145aa5050);
    if (!DAT_1458d0ae8)
        DAT_1458d0ae8 = FUN_1412ad040(&DAT_145abc740);
    FUN_14125be60();
    if (!DAT_145a62f40)
        DAT_145a62f40 = FUN_140a50d30(&DAT_145abc1b0);
    if (!DAT_145a675a0)
        DAT_145a675a0 = FUN_140d45920(&DAT_145abc6e0);
    if (!DAT_1459da218)
        DAT_1459da218 = FUN_140f42370(&DAT_145abbd70);
    if (!DAT_1459d9dd0)
        DAT_1459d9dd0 = FUN_140c1ed60(&DAT_145abd4e0);
    if (!DAT_145aa4708)
        DAT_145aa4708 = FUN_14289a860(&DAT_145aa5250);
    if (!DAT_1459da208)
        DAT_1459da208 = FUN_140d45ed0(&DAT_145abd870);
    if (!DAT_1458d0ae0) {
        DAT_1458d0ae0 = &DAT_145abd6d0;
        FUN_141b10fd0(DAT_145abd6d0.first);
        FUN_141b10d00(DAT_145abd6d0.second);
        DAT_145abd6d0.setting = DAT_1438cce04;
        FUN_140d44f70(DAT_145abd6d0.last);
        DAT_1458d0ae0 = &DAT_145abd6d0;
    }
    if (!DAT_1458e0ae0) {
        DAT_145abc3c0.entry = 0;
        DAT_145abc3c0.size = 0;
        DAT_145abc3c0.active = false;
        DAT_1458e0ae0 = &DAT_145abc3c0;
    }
    if (!DAT_145a65b00)
        DAT_145a65b00 = FUN_140b7a8a0(&DAT_145ab37e0);
    FUN_142113c20(DAT_145a67210, 0, 0, DAT_146541f70, DAT_146541f74);

    context.Restore();
}
}   // namespace f4m_140d3ce10
