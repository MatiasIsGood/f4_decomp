// src/f4staging/f4blk_1412c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"

// @f4 0x1412c05b0
namespace f4m_1412c05b0 {
struct FixedString { const char* data; };
struct DirectionEntry;
struct ReplaceExisting {};
struct DirectionMap {
    uint32_t allocator;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    DirectionEntry* sentinel;
    void* storage;
    DirectionEntry* buckets;
};

extern DirectionMap DAT_14380ac50;
FixedString* FUN_141b42740(FixedString* storage, const char* name);
void FUN_141b427e0(FixedString* storage);
void FUN_141b10830(uint32_t* hash, const char* internedName, uint32_t seed);
bool FUN_1412c3d20(DirectionMap* map, DirectionEntry* buckets, uint32_t hash, const FixedString* name, const uint8_t* value, const ReplaceExisting* replace);
void FUN_1412c51b0(DirectionMap* map);

inline uint32_t HashDirection(const FixedString& name) {
    uint32_t hash;
    FUN_141b10830(&hash, name.data, 0);
    return hash;
}

void FUN_1412c05b0(bool alternate) {
    if (!(DAT_14380ac50.capacity - DAT_14380ac50.freeCount))
        return;
    if (alternate) {
        {
            FixedString key;
            uint8_t code = 0x74;
            const FixedString* direction = FUN_141b42740(&key, "Left");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x75;
            const FixedString* direction = FUN_141b42740(&key, "Right");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x76;
            const FixedString* direction = FUN_141b42740(&key, "Down");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x77;
            const FixedString* direction = FUN_141b42740(&key, "Up");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&key);
        }
    } else {
        {
            FixedString key;
            uint8_t code = 0x54;
            const FixedString* direction = FUN_141b42740(&key, "Left");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x55;
            const FixedString* direction = FUN_141b42740(&key, "Right");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x56;
            const FixedString* direction = FUN_141b42740(&key, "Down");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x57;
            const FixedString* direction = FUN_141b42740(&key, "Up");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.buckets, keyHash, direction, &code, &replace))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&key);
        }
    }
}
}   // namespace f4m_1412c05b0

// @f4 0x1412c0af0
namespace f4m_1412c0af0 {
extern uint64_t DAT_1459da210;
uint64_t FUN_141b289a0(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);

void FUN_1412c0af0(uint64_t argument1,uint64_t argument2,uint64_t argument3)

{
  char value1;
  
  value1 = (char)(FUN_141b289a0((uint64_t)(DAT_1459da210),(uint64_t)(argument1),(uint64_t)(0),(uint32_t)(0xffffffff),(uint64_t)(argument2)));
  if (value1 == '\0') {
    FUN_141b289a0((uint64_t)(DAT_1459da210),(uint64_t)(argument1),(uint64_t)(1),(uint32_t)(0xffffffff),(uint64_t)(argument2));
  }
  FUN_141b289a0((uint64_t)(DAT_1459da210),(uint64_t)(argument1),(uint64_t)(2),(uint32_t)(0xffffffff),(uint64_t)(argument3));
  return;
}
}   // namespace f4m_1412c0af0

// @f4 0x1412c0b80
namespace f4m_1412c0b80 {
class TESImageSpaceModifier : public TESForm
{
public:
    virtual ~TESImageSpaceModifier();
};

extern void* DAT_145aa4388;
extern char DAT_1436e95e9;
extern TESImageSpaceModifier* DAT_1459d66f0;

void FUN_140eb38a0(void* p);
void FUN_140396c50(TESImageSpaceModifier* m);
void FUN_1401e4ee0();
TESForm* FUN_140152c90(uint32_t id);

static TESImageSpaceModifier* GetModifier()
{
    if (!DAT_1436e95e9)
        return 0;
    if (!DAT_1459d66f0)
        DAT_1459d66f0 = dynamic_cast<TESImageSpaceModifier*>(FUN_140152c90(0x162));
    return DAT_1459d66f0;
}

void FUN_1412c0b80()
{
    if (DAT_145aa4388) {
        FUN_140eb38a0(DAT_145aa4388);
        FUN_140396c50(GetModifier());
        FUN_1401e4ee0();
    }
}
}   // namespace f4m_1412c0b80
