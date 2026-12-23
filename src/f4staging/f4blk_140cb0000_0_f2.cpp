// src/f4staging/f4blk_140cb0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140cb0210
namespace f4m_140cb0210 {
struct TESNPC;
struct PlayerCharacter;

struct FaceGenManager
{
    char pad0[0x3228];
    BSSpinLock pendingTextureUpdateLock;  // 0x3228
};

extern "C" FaceGenManager* DAT_1458d0880;
extern "C" PlayerCharacter* DAT_145aa4388;

struct FaceExtraEntry
{
    virtual void firstVirtual() {}
    virtual float release() {}
    char pad0[0x18 - 0x08];
    uint32_t type;            // 0x18
    uint16_t tintIndex;       // 0x1c
    char pad1[0x30 - 0x1e];
    void* paletteColors;      // 0x30
};

struct ColorRecord
{
    char pad0[0x30];
    uint32_t color;           // 0x30
    char pad1[0x40 - 0x34];
    uint8_t flags;            // 0x40
};

struct PaletteColor
{
    ColorRecord* record;      // 0x00
    float intensity;          // 0x08
    char pad0[0x18 - 0x0c];
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T& operator[](uint32_t index) { return ((T*)this->data)[index]; }
};

struct TESNPC
{
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot10() {}
    virtual void slot11() {}
    virtual void slot12() {}
    virtual void AddChange(uint32_t flags) {}  // 0x68
};

struct BGSChargenUtils
{
    char pad0[0x60];
    TESNPC* pTargetNPC;                                     // 0x60
    char pad1[0x370 - 0x68];
    BSTArray<BSTArray<FaceExtraEntry*>*> FaceExtraEntriesA;  // 0x370
    uint32_t uiTempFaceExtra;                               // 0x388
    char pad2[0x514 - 0x38c];
    bool bNeedsCustomizationUpdate;                         // 0x514
};

extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* id);
void FUN_1405bdd00(TESNPC* npc, uint16_t index, float intensity, uint32_t color);
TESNPC* FUN_140da4320(PlayerCharacter* player);
void FUN_140eb8ac0(PlayerCharacter* player, uint16_t index, float intensity, uint32_t color);
int FUN_1402a4560(uint32_t type);
uint32_t FUN_1402a63e0(FaceExtraEntry* entry);
uint32_t FUN_140cb04e0(BGSChargenUtils* self, uint32_t groupIndex, uint32_t entryIndex);
}

// Sets the intensity of one face-extra tint entry.  // src: PDB 1.10.155
void FUN_140cb0210(BGSChargenUtils* self, uint32_t groupIndex, uint32_t entryIndex, float intensity, bool temporary)
{
    if (groupIndex >= self->FaceExtraEntriesA.size)
        return;

    FUN_1400244d0(&DAT_1458d0880->pendingTextureUpdateLock, nullptr);

    BSTArray<FaceExtraEntry*>* entries = self->FaceExtraEntriesA[groupIndex];
    if (entries != nullptr && entryIndex < entries->size)
    {
        FaceExtraEntry* entry = (*entries)[entryIndex];
        if (entry != nullptr)
        {
            float zero = 0.0f;
            uint32_t defaultColor = 0xFFFFFFFF;

            if (intensity > zero)
            {
                if (entryIndex == self->uiTempFaceExtra)
                    self->uiTempFaceExtra = defaultColor;

                if (temporary)
                {
                    uint32_t tempIndex = self->uiTempFaceExtra;
                    if (tempIndex < 0xFFFFFFFFu && entryIndex != tempIndex)
                    {
                        FaceExtraEntry* tempEntry = (*entries)[tempIndex];
                        FUN_1405bdd00(self->pTargetNPC, tempEntry->tintIndex, zero, defaultColor);
                        if (FUN_140da4320(DAT_145aa4388) == self->pTargetNPC)
                            FUN_140eb8ac0(DAT_145aa4388, tempEntry->tintIndex, zero, defaultColor);
                        self->uiTempFaceExtra = defaultColor;
                    }
                }
            }

            if (intensity <= zero)
                goto applyTint;

            if (FUN_1402a4560(entry->type) == 1)
            {
                uint32_t colorIndex = FUN_140cb04e0(self, groupIndex, entryIndex);
                float paletteIntensity;
                if (colorIndex == 0xFFFFFFFF)
                {
                    defaultColor = FUN_1402a63e0(entry);
                    paletteIntensity = entry->release();
                }
                else
                {
                    PaletteColor* colors = (PaletteColor*)entry->paletteColors;
                    defaultColor = 0;
                    PaletteColor& palette = colors[colorIndex];
                    if ((palette.record->flags & 2) == 0)
                        defaultColor = palette.record->color;
                    paletteIntensity = palette.intensity;
                }
                if (paletteIntensity > zero)
                    intensity = paletteIntensity;
            }

        applyTint:
            FUN_1405bdd00(self->pTargetNPC, entry->tintIndex, intensity, defaultColor);
            if (FUN_140da4320(DAT_145aa4388) == self->pTargetNPC)
                FUN_140eb8ac0(DAT_145aa4388, entry->tintIndex, intensity, defaultColor);

            if (temporary)
                self->uiTempFaceExtra = entryIndex;
            else
                self->pTargetNPC->AddChange(0x800);

            self->bNeedsCustomizationUpdate = true;
        }
    }

    BSSpinLock* spinLock = &DAT_1458d0880->pendingTextureUpdateLock;
    long lockCount = (long)spinLock->lockCount;
    if (lockCount - 1 == 0)
    {
        spinLock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&spinLock->lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&spinLock->lockCount);
    }
}
}   // namespace f4m_140cb0210
