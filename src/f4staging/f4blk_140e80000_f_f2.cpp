// src/f4staging/f4blk_140e80000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x140e8f060
namespace f4m_140e8f060 {
// src: PC_PDB_2019 0x140e8f060 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and static names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for float 0x1400088c0, SaveSimpleData<float> 0x1400086d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// AITimer::fTimer (src: PDB 1.10.155), the timers' shared clock, a static member not named in the shared map
extern float DAT_145ac7a08;

// src: PDB 1.10.155 (members, SaveGame; the size, 0x8)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    float fStartTime;
    float fTargetTime;
};

// Saves the start time relative to the shared clock (a start time at either float limit is saved as it is), then the
// target time. The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void AITimer::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    float foffsetStartTime = fStartTime;
    if (fStartTime < FLT_MAX && fStartTime > -FLT_MAX)
        foffsetStartTime -= DAT_145ac7a08;
    apSaveGameBuffer->SaveData(&foffsetStartTime, sizeof(foffsetStartTime), 0);
    apSaveGameBuffer->SaveData(&fTargetTime, sizeof(fTargetTime), 0);
}
}   // namespace f4m_140e8f060

// @f4 0x140e8f110
namespace f4m_140e8f110 {
extern "C" void FUN_140d06e20(void* self, void* dst, uint32_t a, uint32_t b);
extern "C" float DAT_142c48d68;
extern "C" float DAT_142c4b1f4;
extern "C" float DAT_145ac7a08;

extern "C" void FUN_140e8f110(void* self, void* arg)
{
    FUN_140d06e20(arg, self, 4, 4);
    FUN_140d06e20(arg, static_cast<uint8_t*>(self) + 4, 4, 4);
    float* p = reinterpret_cast<float*>(self);
    if (*p < DAT_142c48d68 && *p > DAT_142c4b1f4) {
        *p = *p + DAT_145ac7a08;
    }
}
}   // namespace f4m_140e8f110

// @f4 0x140e8f200
namespace f4m_140e8f200 {
struct SaveStream_140e8f200;
void FUN_140d06e20(SaveStream_140e8f200* stream, void* buffer, uint32_t size, uint32_t elementSize);
extern const float DAT_142c48d68;
extern const float DAT_142c4b1f4;
extern const float DAT_145ac7a08;

void FUN_140e8f200(float* value, SaveStream_140e8f200* stream)
{
    FUN_140d06e20(stream, value, 4, 4);
    if (*value < DAT_142c48d68 && *value > DAT_142c4b1f4)
        *value += DAT_145ac7a08;
}
}   // namespace f4m_140e8f200
