// src/f4staging/f4blk_141fc0000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fc2130
namespace f4m_141fc2130 {
class hkaNURBS {
  public:
    class Point {
      public:
        float point[4];
        Point(float x = 0, float y = 0, float z = 0, float w = 0);
        Point& operator=(const Point&);
        Point operator+(const Point&) const;
    };

  private:
    static int UniqueKnotCount(const hkArray<float>& U, int m);
    static int Bin(int i, int j);
    static void DegreeElevateCurve(int& n, int p, hkArray<float>& U, hkArray<Point>& Pw, int t);
};

// The assignment returns the destination after copying four components.
// @f4-second-body 0x141fc0860
hkaNURBS::Point& FUN_141fc0860(hkaNURBS::Point* self, const hkaNURBS::Point& a) {
    for (int k = 0; k < 4; ++k)
        self->point[k] = a.point[k];
    return *self;
}

// Access the protected storage on the original arrays without downcasting them.
template <class T> struct ArrayExchange : hkArray<T> {
    static __forceinline void swapBuffers(hkArray<T>& lhs, hkArray<T>& rhs) {
        T* ptr = lhs.*&ArrayExchange::m_data;
        lhs.*& ArrayExchange::m_data = rhs.*&ArrayExchange::m_data;
        rhs.*& ArrayExchange::m_data = ptr;
        int count = lhs.*&ArrayExchange::m_size;
        lhs.*& ArrayExchange::m_size = rhs.*&ArrayExchange::m_size;
        rhs.*& ArrayExchange::m_size = count;
        int capacity = lhs.*&ArrayExchange::m_capacityAndFlags;
        lhs.*& ArrayExchange::m_capacityAndFlags = rhs.*&ArrayExchange::m_capacityAndFlags;
        rhs.*& ArrayExchange::m_capacityAndFlags = capacity;
    }
};

// This swap exchanges the temporary knot vector with U, both arrays of floats.
// @f4-second-body 0x141fc86d0
void FUN_141fc86d0(hkArray<float>* self, hkArray<float>& a) {
    ArrayExchange<float>::swapBuffers(*self, a);
}

// The point swap receives Pw first and Qw by reference.
// @f4-second-body 0x141fc8700
void FUN_141fc8700(hkArray<hkaNURBS::Point>* self, hkArray<hkaNURBS::Point>& a) {
    ArrayExchange<hkaNURBS::Point>::swapBuffers(*self, a);
}

// The scalar operator takes a weight followed by a point and returns a point.
extern hkaNURBS::Point FUN_141fc7090(float d, const hkaNURBS::Point& p);

// src: PC_PDB_2019 0x141fc2130
void hkaNURBS::DegreeElevateCurve(int& n, int p, hkArray<float>& U, hkArray<Point>& Pw, int t) {
    int originalCount = n;
    int m = originalCount + p + 1;
    if (t == 0)
        return;

    float bezalfs[4][4], alfs[4];
    Point bpts[4], ebpts[4], Nextbpts[4];
    int nh = originalCount + (UniqueKnotCount(U, m) - 1) * t;
    hkArray<float> Uh(nh + p + t + 2);
    hkArray<Point> Qw(nh + 1);
    int ph = p + t;
    int ph2 = ph / 2;

    // Elevation coefficients for a Bezier span are symmetric.
    bezalfs[0][0] = bezalfs[ph][p] = 1.0f;
    for (int i = 1; i <= ph2; ++i) {
        float inv = 1.0f / Bin(ph, i);
        int lo = hkMath::max2(0, i - t), hi = hkMath::min2(p, i);
        for (int j = lo; j <= hi; ++j) {
            // Normalize the first binomial before multiplying by the second.
            float factors[2];
            factors[1] = (float)Bin(p, j);
            factors[0] = inv * factors[1];
            factors[1] = (float)Bin(t, i - j);
            bezalfs[i][j] = factors[0] * factors[1];
        }
    }
    for (int i = ph2 + 1; i <= ph - 1; ++i) {
        int lo = hkMath::max2(0, i - t), hi = hkMath::min2(p, i);
        for (int j = lo; j <= hi; ++j)
            bezalfs[i][j] = bezalfs[ph - i][p - j];
    }
    int kind = ph + 1;
    int r = -1;
    int a = p;
    int b = p + 1;
    int cind = 1;
    float ua = U[0];
    Qw[0] = Pw[0];
    for (int i = 0; i <= ph; ++i)
        Uh[i] = ua;
    for (int i = 0; i <= p; ++i)
        FUN_141fc0860(&bpts[i], Pw[i]);

    while (b < m) {
        int i = b;
        while (b < m && U[b] == U[b + 1])
            ++b;
        int mul = b - i + 1;
        float ub = U[b];
        int oldr = r;
        r = p - mul;
        int lbz = oldr > 0 ? (oldr + 2) / 2 : 1;
        int rbz = r > 0 ? ph - (r + 1) / 2 : ph;

        // Insert the missing knots and retain the leading points of the next span.
        if (r > 0) {
            float numer = ub - ua;
            for (int k = p; k > mul; --k)
                alfs[k - mul - 1] = numer / (U[a + k] - ua);
            for (int j = 1; j <= r; ++j) {
                int save = r - j;
                int s = mul + j;
                for (int k = p; k >= s; --k) {
                    float alf = alfs[k - s];
                    bpts[k] = FUN_141fc7090(alf, bpts[k]) + FUN_141fc7090(1.0f - alf, bpts[k - 1]);
                }
                Nextbpts[save] = bpts[p];
            }
        }
        for (int j = lbz; j <= ph; ++j) {
            ebpts[j] = Point();
            int lo = hkMath::max2(0, j - t), hi = hkMath::min2(p, j);
            for (int k = lo; k <= hi; ++k)
                ebpts[j] = ebpts[j] + FUN_141fc7090(bezalfs[j][k], bpts[k]);
        }

        // Remove the extra copies of the previous knot from both sides.
        if (oldr > 1) {
            int first = kind - 2;
            int last = kind;
            float den = ub - ua;
            float bet = (ub - Uh[kind - 1]) / den;
            for (int tr = 1; tr < oldr; ++tr) {
                i = first;
                int j = last;
                int kj = j - kind + 1;
                while (j - i > tr) {
                    if (i < cind) {
                        float alf = (ub - Uh[i]) / (ua - Uh[i]);
                        Qw[i] = FUN_141fc7090(alf, Qw[i]) + FUN_141fc7090(1.0f - alf, Qw[i - 1]);
                    }
                    if (j >= lbz) {
                        if (j - tr <= kind - ph + oldr) {
                            float gam = (ub - Uh[j - tr]) / den;
                            ebpts[kj] =
                                FUN_141fc7090(gam, ebpts[kj]) + FUN_141fc7090(1.0f - gam, ebpts[kj + 1]);
                        } else {
                            ebpts[kj] =
                                FUN_141fc7090(bet, ebpts[kj]) + FUN_141fc7090(1.0f - bet, ebpts[kj + 1]);
                        }
                    }
                    ++i;
                    --j;
                    --kj;
                }
                --first;
                ++last;
            }
        }
        if (a != p)
            for (int j = 0; j < ph - oldr; ++j)
                Uh[kind++] = ua;
        for (int j = lbz; j <= rbz; ++j)
            FUN_141fc0860(&Qw[cind++], ebpts[j]);
        if (b < m) {
            for (int j = 0; j < r; ++j)
                bpts[j] = Nextbpts[j];
            for (int j = r; j <= p; ++j)
                FUN_141fc0860(&bpts[j], Pw[b - p + j]);
            a = b;
            ++b;
            ua = ub;
        } else {
            for (int j = 0; j <= ph; ++j)
                Uh[kind + j] = ub;
        }
    }
    FUN_141fc8700(&Pw, Qw);
    FUN_141fc86d0(&Uh, U);
    n = nh;
}
}   // namespace f4m_141fc2130
