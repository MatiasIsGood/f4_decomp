// NiTransform.h: the engine's scaled rigid transform (10 Dec 2026, kit 2026-12-10.2; RedWatchWanderer's request). Layout from
// PC_PDB_2019: class NiTransform, 64 bytes: NiMatrix3 m_Rotate (0x0), NiPoint3 m_Translate (0x30), float m_fScale (0x3c). The
// members are those the shared map names, declared out of line at their addresses. Invert (0x14000ae10, 161 bytes) and
// operator*(const NiPoint3&) (0x14000a540, 195 bytes, returns NiPoint3A) are inline in the game, built from SIMD shuffles; their
// inline bodies are welcome with a byte proof.
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"

class NiStream;

class NiTransform {
public:
    NiPoint3A operator*(const NiPoint3& kPoint) const;                                 // 0x14000a540
    NiTransform operator*(const NiTransform& xform) const;                             // 0x1401a0d00
    void Invert(NiTransform& kDest) const;                                             // 0x14000ae10
    void InvertNonUniform(NiTransform& kDest) const;                                   // 0x1402bf370
    void MakeIdentity();                                                               // 0x141b8fdd0
    bool IsIdentity() const;                                                           // 0x141b8fea0
    void TransformPoints(unsigned short usNumPoints, const float* pfInPoints, float* pfOutPoints) const;   // 0x141b8ff80
    void LoadBinary(NiStream& kStream);                                                // 0x141b90070
    void SaveBinary(NiStream& kStream);                                                // 0x141b900c0

    NiMatrix3 m_Rotate;      // 0x0
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c
};
