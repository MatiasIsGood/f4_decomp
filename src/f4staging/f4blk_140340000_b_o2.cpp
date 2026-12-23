// src/f4staging/f4blk_140340000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x14034b0c0
namespace f4m_14034b0c0 {
extern uint8_t DAT_142c4bf38[];
extern uint8_t DAT_142c7f318[];
extern uint8_t DAT_142c7f458[];
extern uint8_t DAT_142c7f798[];
extern uint8_t DAT_142c7f7e8[];
extern uint8_t DAT_142c7f848[];
extern uint8_t DAT_142c7f8a8[];
extern uint8_t DAT_142c7f8f8[];
extern uint8_t DAT_142c7f938[];
extern uint8_t DAT_142c7f988[];
extern uint8_t DAT_142c7f9d8[];
extern uint8_t DAT_142c7fa18[];
extern uint8_t DAT_142c7fa58[];
extern uint8_t DAT_142c7fa98[];
extern uint8_t DAT_142c7fae0[];
extern uint8_t DAT_142c7fb08[];
extern uint8_t DAT_142c7fb48[];
extern void FUN_140046df0(uint64_t);
extern void FUN_140052c90(uint64_t);
extern void FUN_140139580(uint64_t);
extern void FUN_140140f30(uint64_t);
extern void FUN_140142580(uint64_t);
extern void FUN_140146e10(uint64_t);
extern void FUN_1401690c0(uint64_t);
extern void FUN_140324160(uint64_t);
extern void FUN_140324400(uint64_t);
extern void FUN_140349070(uint64_t);
extern void FUN_14034b360(void);
extern void FUN_141b427e0(uint64_t);

void FUN_14034b0c0(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142c7f458);
  argument1[0xd] = reinterpret_cast<uint64_t>(DAT_142c7f798);
  argument1[0xf] = reinterpret_cast<uint64_t>(DAT_142c7f7e8);
  argument1[0x17] = reinterpret_cast<uint64_t>(DAT_142c7f848);
  argument1[0x19] = reinterpret_cast<uint64_t>(DAT_142c7f8a8);
  argument1[0x1c] = reinterpret_cast<uint64_t>(DAT_142c7f8f8);
  argument1[0x1e] = reinterpret_cast<uint64_t>(DAT_142c7f938);
  argument1[0x20] = reinterpret_cast<uint64_t>(DAT_142c7f988);
  argument1[0x21] = reinterpret_cast<uint64_t>(DAT_142c7f9d8);
  argument1[0x24] = reinterpret_cast<uint64_t>(DAT_142c7fa18);
  argument1[0x27] = reinterpret_cast<uint64_t>(DAT_142c7fa58);
  argument1[0x2a] = reinterpret_cast<uint64_t>(DAT_142c7fa98);
  argument1[0x2b] = reinterpret_cast<uint64_t>(DAT_142c7fae0);
  argument1[0x2e] = reinterpret_cast<uint64_t>(DAT_142c7fb08);
  argument1[0x31] = reinterpret_cast<uint64_t>(DAT_142c7fb48);
  FUN_14034b360();
  FUN_140046df0((uint64_t)(argument1 + 0x5d));
  argument1[0x33] = reinterpret_cast<uint64_t>(DAT_142c7f318);
  FUN_140349070((uint64_t)(argument1 + 0x33));
  FUN_140324160((uint64_t)(argument1 + 0x33));
  argument1[0x31] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  argument1[0x2e] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  FUN_140140f30((uint64_t)(argument1 + 0x2a));
  argument1[0x27] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  FUN_140146e10((uint64_t)(argument1 + 0x24));
  FUN_140142580((uint64_t)(argument1 + 0x21));
  argument1[0x20] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  argument1[0x1e] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  FUN_140139580((uint64_t)(argument1 + 0x1c));
  argument1[0x19] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  FUN_1401690c0((uint64_t)(argument1 + 0x17));
  FUN_140052c90((uint64_t)(argument1 + 0xf));
  FUN_141b427e0((uint64_t)(argument1 + 0xe));
  argument1[0xd] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  FUN_140324400((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14034b0c0

// @f4 0x14034b290
namespace f4m_14034b290 {
struct WeaponTemplate;
struct WeaponAttachment;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern __declspec(thread) bool DAT_146a8c6f9;
extern WeaponTemplate* DAT_1458e3db8;

void* FUN_1403483f0(void* instance);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

class TESObjectWEAP
{
public:
    class Data
    {
    public:
        struct Dispatch
        {
            void* (*destroy)(Data*, uint32_t);
        };

        const Dispatch* dispatch;
        long referenceCount;

        Data() throw()
        {
            FUN_1403483f0(this);
            extern const Dispatch DAT_142c7f3b8;
            dispatch = &DAT_142c7f3b8;
        }
    };

    void FUN_14034b290();

private:
    template <class T>
    T& Field(size_t offset)
    {
        return *reinterpret_cast<T*>(reinterpret_cast<uint8_t*>(this) + offset);
    }

    const Data::Dispatch* DataDispatch() { return Field<const Data::Dispatch*>(0x198); }
    Data* EmbeddedData() { return reinterpret_cast<Data*>(reinterpret_cast<uintptr_t>(this) + 0x198); }
    WeaponAttachment*& FirstAttachment() { return Field<WeaponAttachment*>(0x2d8); }
    WeaponAttachment*& SecondAttachment() { return Field<WeaponAttachment*>(0x2e0); }
    WeaponTemplate*& Template() { return Field<WeaponTemplate*>(0xf8); }
};

void TESObjectWEAP::FUN_14034b290()
{
    AllocationContextScope allocation;
    allocation.Enter(0x62);

    if (EmbeddedData()->referenceCount)
        _InterlockedDecrement(&EmbeddedData()->referenceCount);

    Data* data = EmbeddedData();
    DataDispatch()->destroy(data, 0);
    if (data)
        new (data) Data;
    _InterlockedIncrement(&EmbeddedData()->referenceCount);

    FirstAttachment() = 0;
    SecondAttachment() = 0;
    WeaponTemplate* weaponTemplate = 0;
    if (!DAT_146a8c6f9)
        weaponTemplate = DAT_1458e3db8;
    Template() = weaponTemplate;
    allocation.Leave();
}
}   // namespace f4m_14034b290
