// src/f4staging/f4blk_1426e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1426ec040
namespace f4m_1426ec040 {
class BSFixedString
{
public:
    BSFixedString();
    const char* QString() const;
    void* data;
};

void FUN_141b41e60(BSFixedString* str);

int BSsprintf(char* buffer, uint64_t size, const char* format, ...);

class VirtualMachine_1426ec040
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void GetHandleString(uint64_t handle, BSFixedString& out);
};

extern VirtualMachine_1426ec040* DAT_14671e578;

namespace BSScript
{
    class Object
    {
    public:
        uint64_t GetHandle() const;
        void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const;

        uint32_t flags;
        void* pType;
        BSFixedString sCurrentState;
        void* pLockStructure;
        uint64_t hHandle;
        uint32_t uiRefCountAndHandleLock;
    };
}

struct ObjectTypeInfo_1426ec040
{
    void* unk00;
    void* unk08;
    BSFixedString name;
};

// src: PC_PDB_2019 0x1426ec040
void BSScript::Object::CastToString(char* asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const
{
    BSFixedString shandleString;
    DAT_14671e578->GetHandleString(GetHandle(), shandleString);
    if (abObjectHandleOnly) {
        const char* handleText = shandleString.QString();
        strcpy_s(asBuffer, auiBufferSize, handleText);
    } else {
        BSsprintf(asBuffer, auiBufferSize, "[%s <%s>]",
                  static_cast<ObjectTypeInfo_1426ec040*>(pType)->name.QString(), shandleString.QString());
    }
    FUN_141b41e60(&shandleString);
}
}   // namespace f4m_1426ec040

// @f4 0x1426ec110
namespace f4m_1426ec110 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

class Notifier_1426ec110
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Notify();      // slot 6 (0x30)
};

extern Notifier_1426ec110* DAT_14671e578;

struct Owner_1426ec110
{
    char pad00[0x20];
    void* value;                // 0x20
    volatile long lock;         // 0x28

    void* FUN_1426ec110();
};

void* Owner_1426ec110::FUN_1426ec110()
{
    DAT_14671e578->Notify();
    uint32_t spins = 0;
    for (;;)
    {
        long state = lock;
        if (state < 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
            continue;
        }
        uint32_t locked = state | 0x80000000u;
        if (_InterlockedCompareExchange(&lock, locked, state) == state)
        {
            _mm_mfence();
            void* result = value;
            _mm_mfence();
            lock = state;
            return result;
        }
    }
}
}   // namespace f4m_1426ec110

// @f4 0x1426ec190
namespace f4m_1426ec190 {
class DispatchInterface1426ec190_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_14270e710(uint64_t, uint64_t);
class DispatchInterface1426ec190_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_14270faa0(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1426f4290(uint64_t);
uint64_t FUN_1426ef530(uint64_t, uint64_t);

uint64_t FUN_1426ec190(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult271 = reinterpret_cast<DispatchInterface1426ec190_1b*>(arg2)->Invoke();
    FUN_14270e710(callResult271, arg1 + 0x10);
    const uint64_t callResult511 = reinterpret_cast<DispatchInterface1426ec190_33*>(arg2)->Invoke();
    const uint64_t callResult671 = FUN_14270faa0(callResult511, arg1 + 0x8, arg2);
    const uint8_t value721 = *reinterpret_cast<const uint8_t*>(arg1);
    if ((value721 & 1) == 0) {
        return callResult671;
    } else {
        const uint64_t value771 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t callResult811 = FUN_1426f4290(value771);
        if (static_cast<uint32_t>(callResult811) == 0) {
            return callResult811;
        } else {
            uint64_t loopValue1 = (arg1 + 0x30);
            uint64_t loopValue2 = static_cast<uint64_t>(static_cast<uint32_t>(callResult811));
            for (;;) {
                const uint64_t callResult1021 = FUN_1426ef530(loopValue1, arg2);
                loopValue1 = (loopValue1 + 16);
                loopValue2 = (loopValue2 - 1);
                if (loopValue2 != 0) {
                    continue;
                } else {
                    return callResult1021;
                }
            }
        }
    }
}
}   // namespace f4m_1426ec190
