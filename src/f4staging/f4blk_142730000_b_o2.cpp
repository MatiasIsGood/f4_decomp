// src/f4staging/f4blk_142730000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14273b1d0
namespace f4m_14273b1d0 {
class DispatchInterface14273b1d0_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};
uint64_t FUN_140466520(uint64_t, uint32_t);

void FUN_14273b1d0(uint64_t arg1, uint64_t arg2)
{
    uint16_t outputValue1;
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg2 + 0x18);
    outputValue1 = static_cast<uint16_t>(0xffff);
    if ((value61 == 0) || ((*reinterpret_cast<const uint64_t*>(arg2 + 0x10)) == 0)) {
        const uint64_t value761 = *reinterpret_cast<const uint64_t*>(arg2);
        reinterpret_cast<DispatchInterface14273b1d0_5c*>(arg2)->Invoke(2, reinterpret_cast<uintptr_t>(&outputValue1));
    } else {
        const uint64_t callResult401 = FUN_140466520(arg2, 2);
        if (!(static_cast<uint32_t>(callResult401) != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
            const uint16_t value531 = outputValue1;
            const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value491 + 0x10);
            *reinterpret_cast<uint16_t*>(value581) = static_cast<uint16_t>(static_cast<uint32_t>(value531));
            *reinterpret_cast<uint64_t*>(value491 + 0x10) = (*reinterpret_cast<const uint64_t*>(value491 + 0x10) + 2);
        }
    }
}
}   // namespace f4m_14273b1d0

// @f4 0x14273b240
namespace f4m_14273b240 {
uint32_t FUN_14273b240(const void* self)
{
    return *reinterpret_cast<const uint16_t*>(static_cast<const unsigned char*>(self) + 0xbfd0);
}
}   // namespace f4m_14273b240

// @f4 0x14273b250
namespace f4m_14273b250 {
// src: PC_PDB_2019 0x14273b250 BSScript::Internal::VirtualMachine::CleanupSave

extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct MemoryContextScope {  // src: reasoned
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};

namespace BSScript {
namespace Internal {
class WritableStringTable { public: void Clear(); char pad[0x30]; };
class WritableTypeTable { public: void Clear(); };
class VirtualMachine {
public:
    virtual void CleanupSave();
    char pad[0xbfd4 - 8];
    unsigned int uiSaveObjectCount;   // 0xbfd4
    unsigned int uiSaveStructCount;   // 0xbfd8
    unsigned int uiSaveArrayCount;    // 0xbfdc
    WritableStringTable kWritableStringTable;  // 0xbfe0
    WritableTypeTable kWritableTypeTable;      // 0xc010
};

void VirtualMachine::CleanupSave()
{
    MemoryContextScope scope(0x12);
    uiSaveStructCount = 0;
    uiSaveArrayCount = 0;
    uiSaveObjectCount = 0;
    kWritableStringTable.Clear();
    kWritableTypeTable.Clear();
    scope.Restore();
}
}
}
}   // namespace f4m_14273b250
