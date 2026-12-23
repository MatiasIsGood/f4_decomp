// src/f4staging/f4blk_142860000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"

// @f4 0x14286aba0
namespace f4m_14286aba0 {
// src: PC_PDB_2019 0x14286aba0
namespace {
double Gauss1D(double aX, double aSigma)
{
    return exp(-(aX * aX) / (aSigma * 2.0 * aSigma)) / sqrt(aSigma * 6.2831853f * aSigma);
}
}
double FUN_14286aba0(double aX, double aSigma) { return Gauss1D(aX, aSigma); }
}   // namespace f4m_14286aba0

// @f4 0x14286ac00
namespace f4m_14286ac00 {
extern void FUN_141b15ea0(const char *format, ...);
extern bool FUN_141b10ff0(BSTArrayHeapAllocator *, unsigned, unsigned);
extern bool FUN_141b11070(BSTArrayHeapAllocator *, unsigned, unsigned, unsigned,
                          unsigned, unsigned);

struct BlurWeights : BSTArrayHeapAllocator, BSTArrayBase {
  void resize(unsigned count) {
    if (count && count != size && count > capacity) {
      bool ok;
      if (!capacity)
        ok = FUN_141b10ff0(this, count, sizeof(float));
      else
        ok = FUN_141b11070(this, count, size, 0, 0, sizeof(float));
      if (!ok)
        return;
    }
    size = count;
  }
  bool empty() const { return size == 0; }
  struct Iterator {
    float *p;
    Iterator(float *value) : p(value) {}
    float &operator*() const { return *p; }
    Iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const Iterator &o) const { return p != o.p; }
  };
  Iterator begin() const { return empty() ? 0 : static_cast<float *>(data); }
  Iterator end() const {
    return empty() ? 0 : static_cast<float *>(data) + size;
  }
  float &operator[](unsigned i) { return static_cast<float *>(data)[i]; }
};
extern BlurWeights DAT_146723bc8;

// src: STRING "Computing AO blur kernel"
bool ComputeAOBlurKernel(float sigma) {
  unsigned width = static_cast<unsigned>(ceilf(sigma * 6.0f));
  if (!(width & 1))
    ++width;
  FUN_141b15ea0("Computing AO blur kernel with sigma=%f (width=%u)...", sigma,
                width);
  if (width > 16)
    return false;

  DAT_146723bc8.resize(width);
  float sum = 0.0f;
  float upper = 3.0f * sigma;
  float lower = -upper;
  for (unsigned i = 0; i < width; ++i) {
    float t = static_cast<float>(i) / (width - 1);
    double x = lower + t * (upper - lower);
    double deviation = sigma;
    float weight =
        static_cast<float>(exp(-(x * x / (2.0 * deviation * deviation))) /
                           sqrt((2.0 * 3.1415927f) * deviation * deviation));
    DAT_146723bc8[i] = weight;
    sum += weight;
  }
  for (float &weight : DAT_146723bc8)
    weight /= sum;
  return true;
}
}   // namespace f4m_14286ac00
