// BSScaleformExternalTexture.h: BSScaleformExternalTexture (class, 0x18): a texture handed to a Scaleform movie
// Header wave, 10 Dec 2026, for UISaveLoadManager: written from the PC_PDB_2019 facts (credit: mathisto). The compiler's own
// layout equals the PDB field by field (spGamebryoTexture 0, uiRenderTarget 8, TexturePath 0x10, size 0x18).
// Methods: the ones the PDB links to a 1.10.163 address, out of line. The constructor and destructor are declared always,
// so the class never gets an implicit one (the game's release the texture and the string). QRenderTarget has two kept
// copies (0x1422e6ce0, 0x1422e6d00); SetTextureRenderTarget and QRenderTarget are not bound in the shared map yet.
// Flag-only under Q5: a private copy stays accepted (counted as Q5 debt); including this header is preferred.
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPointer_NiTexture.h"

class BSScaleformExternalTexture
{
public:
    BSScaleformExternalTexture();   // 0x142114320
    ~BSScaleformExternalTexture();   // 0x142114350
    void ReleaseTexture();   // 0x1421143f0
    bool SetTexture(NiTexture* apTexture);   // 0x142114450
    bool SetTextureRenderTarget(const BSFixedString& arName, unsigned int auiRenderTarget);   // 0x142114530
    NiTexture* QGamebryoTexture() const;   // 0x142114570
    bool LoadPNG(const BSFixedString& arPath);   // 0x142114580
    const char* GetTextureName() const;   // 0x142114620
    unsigned int QRenderTarget() const;   // 0x1422e6ce0

    NiPointer<NiTexture> spGamebryoTexture;   // 0x0
    unsigned int uiRenderTarget;   // 0x8
    BSFixedString TexturePath;   // 0x10
};
