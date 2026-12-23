// src/f4staging/f4blk_141ec0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ecf050
namespace f4m_141ecf050 {
// Stand-in layouts for the Havok behaviour classes this function reads.
// hkbDelayedModifier is 112 bytes with hkbModifierWrapper as its base at 0; the
// 88-byte hkbModifier region is declared as address-named stand-in fields.
typedef float hkFloat32;
typedef unsigned char hkBool;

class hkbModifier
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
};

class hkbModifierWrapper : public hkbModifier
{
public:
    void* m_Child;
};

class hkbDelayedModifier : public hkbModifierWrapper
{
public:
    hkFloat32 m_delaySeconds;
    hkFloat32 m_durationSeconds;
    hkFloat32 m_secondsElapsed;
    hkBool m_isActive;

protected:
    bool isChildActive() const;
};

// src: PC_PDB_2019 0x141ecf050
bool hkbDelayedModifier::isChildActive() const
{
    return m_Child != 0 && m_secondsElapsed >= m_delaySeconds &&
           (m_durationSeconds == 0.0f ||
            m_secondsElapsed - m_delaySeconds <= m_durationSeconds);
}
}   // namespace f4m_141ecf050

// @f4 0x141ecfa50
namespace f4m_141ecfa50 {
extern float DAT_143863e80;
extern void FUN_141ed0150(void);

void FUN_141ecfa50(int64_t argument1,uint64_t argument2,float argument3)
{
  if ((*(char *)(argument1 + 0xb0) == '\0') &&
     ((DAT_143863e80 == *(float *)(argument1 + 0xd0) || (DAT_143863e80 == *(float *)(argument1 + 0xd4)))
     )) {
    FUN_141ed0150();
  }
  *(float *)(argument1 + 0xcc) = *(float *)(argument1 + 200);
  *(float *)(argument1 + 200) = *(float *)(argument1 + 200) + argument3;
  return;
}
}   // namespace f4m_141ecfa50
