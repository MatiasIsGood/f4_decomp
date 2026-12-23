// src/f4staging/f4blk_141fc0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fc32e0
namespace f4m_141fc32e0 {
class hkaNURBS {
  static float OneBasisFun(int p, int m, const hkArray<float> &U, int i, float u);
};

// src: PC_PDB_2019 0x141fc32e0
float hkaNURBS::OneBasisFun(int p, int m, const hkArray<float> &U, int i, float u) {
  if ((i == 0 && u == U[0]) || (i == m - p - 1 && u == U[m]))
    return 1.0f;
  const hkArray<float> &knots = U;
  if (u < knots[i] || u >= knots[i + p + 1])
    return 0.0f;
  float N[4];
  for (int j = 0; j <= p; ++j) {
    if (u >= knots[i + j] && u < knots[i + j + 1])
      N[j] = 1.0f;
    else
      N[j] = 0.0f;
  }
  for (int k = 1; k <= p; ++k) {
    float saved = N[0] == 0.0f ? 0.0f : (u - knots[i]) * N[0] / (knots[i + k] - knots[i]);
    for (int j = 0; j < p - k + 1; ++j) {
      float left = knots[i + j + 1], right = knots[i + j + k + 1];
      if (N[j + 1] == 0.0f) {
        N[j] = saved;
        saved = 0.0f;
      } else {
        float temp = N[j + 1] / (right - left);
        N[j] = saved + (right - u) * temp;
        saved = (u - left) * temp;
      }
    }
  }
  return N[0];
}
}   // namespace f4m_141fc32e0

// @f4 0x141fc36e0
namespace f4m_141fc36e0 {
// src: PC_PDB_2019 (class hkaNURBS, 1 byte, static members)
class hkaNURBS
{
    static void DersBasisFuns(int i, float u, int p, int n, const hkArray<float, hkContainerHeapAllocator>& U,
        float (* const ders)[4]);
};

// Basis functions and their derivatives (The NURBS Book, algorithm A2.3).
// src: PC_PDB_2019 0x141fc36e0
void hkaNURBS::DersBasisFuns(int i, float u, int p, int n, const hkArray<float, hkContainerHeapAllocator>& U,
    float (* const ders)[4])
{
    float right[4];
    float left[4];
    float ndu[4][4];
    float a[2][4];
    ndu[0][0] = 1.0f;
    for (int j = 1; j <= p; j++)
    {
        left[j] = u - U[i + 1 - j];
        right[j] = U[i + j] - u;
        float saved = 0.0f;
        for (int r = 0; r < j; r++)
        {
            // lower triangle
            ndu[j][r] = right[r + 1] + left[j - r];
            float temp = ndu[r][j - 1] / ndu[j][r];
            // upper triangle
            ndu[r][j] = saved + right[r + 1] * temp;
            saved = left[j - r] * temp;
        }
        ndu[j][j] = saved;
    }
    for (int j = 0; j <= p; j++)
        ders[0][j] = ndu[j][p];

    // derivatives
    for (int r = 0; r <= p; r++)
    {
        int s1 = 0;
        int s2 = 1;
        a[0][0] = 1.0f;
        for (int k = 1; k <= n; k++)
        {
            float d = 0.0f;
            int rk = r - k;
            int pk = p - k;
            if (r >= k)
            {
                a[s2][0] = a[s1][0] / ndu[pk + 1][rk];
                d = a[s2][0] * ndu[rk][pk];
            }
            int j1;
            if (rk >= -1)
                j1 = 1;
            else
                j1 = -rk;
            int j2;
            if (r - 1 <= pk)
                j2 = k - 1;
            else
                j2 = p - r;
            for (int j = j1; j <= j2; j++)
            {
                a[s2][j] = (a[s1][j] - a[s1][j - 1]) / ndu[pk + 1][rk + j];
                d += a[s2][j] * ndu[rk + j][pk];
            }
            if (r <= pk)
            {
                a[s2][k] = -a[s1][k - 1] / ndu[pk + 1][r];
                d += a[s2][k] * ndu[r][pk];
            }
            ders[k][r] = d;
            int j = s1;
            s1 = s2;
            s2 = j;
        }
    }

    // multiply through by the correct factors
    int r = p;
    for (int k = 1; k <= n; k++)
    {
        for (int j = 0; j <= p; j++)
            ders[k][j] *= r;
        r *= p - k;
    }
}
}   // namespace f4m_141fc36e0
