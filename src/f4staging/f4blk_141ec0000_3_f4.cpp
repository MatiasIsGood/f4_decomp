// src/f4staging/f4blk_141ec0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ec3d90
namespace f4m_141ec3d90 {
extern hkBool FUN_141ec3d70(int);
extern hkBool FUN_141ec3d50(int);
extern float FUN_141ec4070(int);
extern float FUN_141ec4010(int);
extern int FUN_1416ddfb0(int, const char *, const char *, int);
extern const char DAT_142e9d3c0[], DAT_142e9d450[], DAT_142e9d490[],
    DAT_142e9d510[], DAT_142e9d590[];
class hkaSplineCompressedAnimation {
public:
  class TrackCompressionParams {
  public:
    float m_rotationTolerance, m_translationTolerance, m_scaleTolerance,
        m_floatingTolerance;
    unsigned short m_rotationDegree, m_translationDegree, m_scaleDegree,
        m_floatingDegree;
    unsigned char m_rotationQuantizationType, m_translationQuantizationType,
        m_scaleQuantizationType, m_floatQuantizationType;
    hkBool isOk() const;
  };
};
// src: PC_PDB_2019 0x141ec3d90
hkBool hkaSplineCompressedAnimation::TrackCompressionParams::isOk() const {
  const int translationQuantization = m_translationQuantizationType;
  bool quantization = FUN_141ec3d70(translationQuantization) &&
                      FUN_141ec3d50(m_rotationQuantizationType) &&
                      FUN_141ec3d70(m_scaleQuantizationType) &&
                      FUN_141ec3d70(m_floatQuantizationType);
  const float translationTolerance = m_translationTolerance;
  bool tolerances = translationTolerance >= 0 && !(m_rotationTolerance < 0) &&
                    !(m_scaleTolerance < 0) && !(m_floatingTolerance < 0);
  if (!(translationTolerance >= FUN_141ec4070(translationQuantization))) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << DAT_142e9d3c0;
    FUN_1416ddfb0(0xabba5a61, assertBuf, DAT_142e9d450, 77);
  }
  if (m_scaleTolerance < FUN_141ec4070(m_scaleQuantizationType)) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << DAT_142e9d490;
    FUN_1416ddfb0(0xabba5a62, assertBuf, DAT_142e9d450, 82);
  }
  if (m_floatingTolerance < FUN_141ec4070(m_floatQuantizationType)) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << DAT_142e9d510;
    FUN_1416ddfb0(0xabba5a63, assertBuf, DAT_142e9d450, 87);
  }
  if (m_rotationTolerance <
      FUN_141ec4010(m_rotationQuantizationType) * 0.16260162f) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << DAT_142e9d590;
    FUN_1416ddfb0(0xabba5a64, assertBuf, DAT_142e9d450, 98);
  }
  return quantization && tolerances;
}
}   // namespace f4m_141ec3d90
