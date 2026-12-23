// src/f4staging/f4blk_141370000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1413720d0
namespace f4m_1413720d0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_1413720d0 {
    uint8_t unk00[0x604];
    BSSpinLock lock;
    uint8_t unk60c[8];
    int32_t val614;
};

extern "C" {
extern void* DAT_1458d0ac0;
float FUN_140d1db20(void* p);
}

void FUN_1413720d0(Obj_1413720d0* self) {
    LockGuard guard(&self->lock);
    float f = FUN_140d1db20(DAT_1458d0ac0) * 1000.0f;
    self->val614 = static_cast<int32_t>(static_cast<int64_t>(f));
}
}   // namespace f4m_1413720d0

// @f4 0x1413723b0
namespace f4m_1413723b0 {
extern float DAT_143815068;
struct Fader { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void Start(float); };
struct Menu {
    char pad[0xb0]; Fader* fader;
    void FUN_1413723b0(float duration);
};
void Menu::FUN_1413723b0(float duration) {
    if (fader) fader->Start(duration > 0.0f ? duration : DAT_143815068);
}
}   // namespace f4m_1413723b0

// @f4 0x1413723e0
namespace f4m_1413723e0 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t spin);
extern "C" void FUN_141377cd0(void* self, void* a, void* b, BSSpinLock* lock, float f);
extern float DAT_143815050;
extern float DAT_142c54428;

struct SpinGuard {
    BSSpinLock* l;
    SpinGuard(BSSpinLock* p) : l(p) { FUN_1400244d0(p, 0); }
    ~SpinGuard()
    {
        if (l) {
            l->Unlock();
        }
    }
};

struct Obj {
    char pad0[0x5F8];
    BSSpinLock lockB;
    uint8_t flagB;
    char pad1[0x8720 - 0x601];
    BSSpinLock lockA;
    void* p0;
    void* p1;
};

static inline void Swap(void*& x, void*& y)
{
    void* t = x;
    x = y;
    y = t;
}

void FUN_1413723e0(Obj* self, float f)
{
    BSSpinLock* a = &self->lockA;
    {
        SpinGuard g(a);
        Swap(self->p1, self->p0);
    }
    uint8_t flag;
    {
        SpinGuard g(&self->lockB);
        flag = self->flagB;
    }
    if (!flag) {
        if (!(f > 0.0f))
            f = DAT_142c54428 * DAT_143815050;
        FUN_141377cd0(self, &self->p0, &self->p1, a, f);
    }
}
}   // namespace f4m_1413723e0

// @f4 0x1413724f0
namespace f4m_1413724f0 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t spin);
extern "C" void FUN_141377cd0(void* self, void* a, void* b, BSSpinLock* lock, float f);
extern float DAT_143815050;
extern float DAT_142c54428;

struct SpinGuard {
    BSSpinLock* l;
    SpinGuard(BSSpinLock* p) : l(p) { FUN_1400244d0(p, 0); }
    ~SpinGuard()
    {
        if (l) {
            l->Unlock();
        }
    }
};

struct Obj {
    char pad0[0x5F8];
    BSSpinLock lockB;
    uint8_t flagB;
    char pad1[0x8738 - 0x601];
    BSSpinLock lockA;
    void* p0;
    void* p1;
};

static inline void Swap(void*& x, void*& y)
{
    void* t = x;
    x = y;
    y = t;
}

void FUN_1413724f0(Obj* self, float f)
{
    BSSpinLock* a = &self->lockA;
    {
        SpinGuard g(a);
        Swap(self->p1, self->p0);
    }
    uint8_t flag;
    {
        SpinGuard g(&self->lockB);
        flag = self->flagB;
    }
    if (!flag) {
        if (!(f > 0.0f))
            f = DAT_142c54428 * DAT_143815050;
        FUN_141377cd0(self, &self->p0, &self->p1, a, f);
    }
}
}   // namespace f4m_1413724f0

// @f4 0x141372600
namespace f4m_141372600 {
class BSPrecisionTimer
{
	public:
		static __int64 GetTimer();
};

extern float DAT_143845850;   // timer ticks per millisecond
extern float DAT_143845854;   // milliseconds per timer tick
static const float kfUpdateShare = 0.9f;
static const float kfDispatchShare = 0.05f;

namespace BSScript
{
	class IVirtualMachine
	{
		public:
			virtual ~IVirtualMachine();
			virtual void unk08();
			virtual void unk10();
			virtual void unk18();
			virtual void Update( float afUpdateBudget );   // 20
	};
}

class GameVM
{
	public:
		void ForceFullUpdate( float aTimeInMS );
		void UpdateGameTime();
		void Update( float afBudget );
		void DispatchRenderSafeCalls( float afBudget );
		void DispatchPostRenderCalls( float afBudget );

		uint8_t unk000[0xb0];                  // 000
		BSScript::IVirtualMachine* pImpl;      // 0b0 (BSTSmartPointer<IVirtualMachine>)
};

// src: PC_PDB_2019 0x141372600
void GameVM::ForceFullUpdate( float aTimeInMS )
{
	UpdateGameTime();
	__int64 iStart = BSPrecisionTimer::GetTimer();
	__int64 iDuration = (__int64)( DAT_143845850 * aTimeInMS );
	while ( BSPrecisionTimer::GetTimer() - iStart <= iDuration )
	{
		float fRemaining = (float)( iStart + iDuration - BSPrecisionTimer::GetTimer() ) * DAT_143845854;
		float fUpdate = fRemaining * kfUpdateShare;
		float fDispatch = fRemaining * kfDispatchShare;
		Update( fUpdate );
		DispatchRenderSafeCalls( fDispatch );
		DispatchPostRenderCalls( fDispatch );
		pImpl->Update( 0.0f );
	}
}
}   // namespace f4m_141372600

// @f4 0x141372f30
namespace f4m_141372f30 {
void FUN_1412cb4e0(char*);
void FUN_1412eadb0(char*, char*, char*);
void FUN_1412eb230(char*, char*, char*);
void FUN_1412eb630(char*, char*);
void FUN_1413136f0(char*, char*);
void FUN_14147ac50(char*, char*);
void FUN_141327540(char*, char*);
void FUN_141330a90(char*, char*);
void FUN_1413370d0(char*, char*);
void FUN_141337270(char*, char*);
void FUN_1413374e0(char*, char*);
void FUN_141353d70(char*, char*);
void FUN_14146c170(char*, char*);
void FUN_14146df10(char*, char*);
void FUN_14146e360(char*, char*);
void FUN_141474e00(char*, char*);
void FUN_14147fa50(char*, char*);
extern char* DAT_1459da220;
extern char* DAT_1459da228;
extern char* DAT_1459da230;
extern char* DAT_145adc8f8;
extern char* DAT_145adcbb0;
extern char* DAT_145adccc0;
extern char* DAT_145adcde0;
extern char* DAT_145adcf00;
extern char* DAT_145add090;
extern char* DAT_145add3c0;
extern char* DAT_145add3c8;
extern char* DAT_145add3d0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141372f30(char* arg0, char* arg1)
{
    char* value1 = DAT_145adc8f8;
    FUN_1412cb4e0(value1);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x1E0));
    char* value4 = DAT_145adcbb0;
    char* result5 = (*reinterpret_cast<char* (***)(char*)>((arg0 + 0x1E0)))[6]((arg0 + 0x1E0));
    FUN_1412eadb0(value4, arg1, result5);
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x1E0));
    char* value8 = DAT_145adcbb0;
    char* result9 = (*reinterpret_cast<char* (***)(char*)>((arg0 + 0x1E0)))[6]((arg0 + 0x1E0));
    FUN_1412eb230(value8, arg1, result9);
    char* value11 = DAT_145adcbb0;
    FUN_1412eb630(value11, arg1);
    char* value13 = DAT_145adccc0;
    FUN_1413136f0(value13, arg1);
    char* value15 = DAT_1459da220;
    FUN_14147ac50(value15, arg1);
    char* value17 = DAT_145adcde0;
    FUN_141327540(value17, arg1);
    char* value19 = DAT_1459da228;
    FUN_141330a90(value19, arg1);
    char* value21 = DAT_145adcf00;
    FUN_1413370d0(value21, arg1);
    char* value23 = DAT_145adcf00;
    FUN_141337270(value23, arg1);
    char* value25 = DAT_145adcf00;
    FUN_1413374e0(value25, arg1);
    char* value27 = DAT_145add090;
    FUN_141353d70(value27, arg1);
    char* value29 = DAT_145add3c0;
    FUN_14146c170(value29, arg1);
    char* value31 = DAT_1459da230;
    FUN_14146df10(value31, arg1);
    char* value33 = DAT_1459da230;
    FUN_14146e360(value33, arg1);
    char* value35 = DAT_145add3c8;
    FUN_141474e00(value35, arg1);
    char* value37 = DAT_145add3d0;
    FUN_14147fa50(value37, arg1);
    char* value39 = *reinterpret_cast<char**>((arg0 + 0xB0));
    char* value40 = *reinterpret_cast<char**>(value39);
    (*reinterpret_cast<void (***)(char*, char*)>(value39))[42](value39, arg1);
}
}   // namespace f4m_141372f30
