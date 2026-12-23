// src/f4staging/f4blk_140eb0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140eb1cd0
namespace f4m_140eb1cd0 {
extern float DAT_142c4b1f0;
extern float DAT_143719450;

void FUN_140eb1cd0(void *object) {
  char *bytes = static_cast<char *>(object);
  float limit = DAT_142c4b1f0;
  ++*reinterpret_cast<uint32_t *>(bytes + 0xa08);
  if (limit == *reinterpret_cast<const float *>(bytes + 0xa0c)) {
    *reinterpret_cast<float *>(bytes + 0xa0c) = DAT_143719450;
  }
}
}   // namespace f4m_140eb1cd0

// @f4 0x140eb1d00
namespace f4m_140eb1d00 {
extern float DAT_142c4b1f0;
extern float DAT_143719450;

float FUN_140eb1d00(uint64_t arg1)
{
    const float value1 = DAT_142c4b1f0;
    *reinterpret_cast<uint32_t*>(arg1 + 0xa10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0xa10) + 1);
    const float value141 = *reinterpret_cast<const float*>(arg1 + 0xa14);
    if (value1 != value141) {
        return value1;
    } else {
        const float value231 = DAT_143719450;
        *reinterpret_cast<float*>(arg1 + 0xa14) = value231;
        return value231;
    }
}
}   // namespace f4m_140eb1d00

// @f4 0x140eb1d30
namespace f4m_140eb1d30 {
extern "C" {
    extern float DAT_145ac7a08;
}

struct Target_140eb1d30 {
    uint8_t unk00[0xa18];
    float value;
};

extern "C" bool FUN_140eb1d30(Target_140eb1d30* self)
{
    float val = self->value;
    float sub = DAT_145ac7a08;
    val -= sub;
    if (!(val <= 0.0f))
    {
        return false;
    }
    return true;
}
}   // namespace f4m_140eb1d30

// @f4 0x140eb1e40
namespace f4m_140eb1e40 {
class NiAVObject;
class Actor;
class PlayerCharacter;
class TESObjectREFR;
class bhkCharacterController;

class RefCountObject140eb1e40
{
public:
    virtual void unk00();
    virtual void deleteThis();
    long refCount;

    void addRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void release()
    {
        long remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((remaining & 0x3ff) == 0)
            deleteThis();
    }
};

class TESObjectREFR
{
public:
    char unk00[0x20];
    RefCountObject140eb1e40 handleRefObject;
    char unk30[0xa8];
    float height;
};

class Actor
{
public:
    char unk00[0xd8];
    float height;
};

class PlayerCharacter : public Actor
{
public:
    bool IsStandingOnFurniture();
};

class bhkNPCollisionObject
{
public:
    char unk00[0x10];
    NiAVObject* sceneObject;
};

bhkCharacterController* FUN_140d73a00(const Actor* actor);
bhkNPCollisionObject* FUN_141d9a890(const bhkCharacterController* controller);
TESObjectREFR* FUN_140408580(NiAVObject* object);
bool FUN_14047c9a0(const TESObjectREFR* reference);

// src: PC_PDB_2019 0x140eb1e40
bool PlayerCharacter::IsStandingOnFurniture()
{
    bool result = false;
    bhkCharacterController* controller = FUN_140d73a00(this);
    if (controller)
    {
        bhkNPCollisionObject* supportBody = FUN_141d9a890(controller);
        NiAVObject* sceneObject = supportBody ? supportBody->sceneObject : 0;
        TESObjectREFR* reference = FUN_140408580(sceneObject);
        if (reference)
        {
            reference->handleRefObject.addRef();
            if (FUN_14047c9a0(reference))
            {
                float supportHeight = reference->height + 20.0f;
                if (supportHeight < this->height)
                    result = true;
            }
            reference->handleRefObject.release();
        }
    }
    return result;
}
}   // namespace f4m_140eb1e40
