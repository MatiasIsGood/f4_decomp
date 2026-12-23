// src/f4staging/f4blk_1408c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1408cc180
namespace f4m_1408cc180 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& other) const {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3 Cross(const NiPoint3& other) const {
        return NiPoint3(y * other.z - z * other.y,
                        z * other.x - x * other.z,
                        x * other.y - y * other.x);
    }

    float Dot(const NiPoint3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

struct SimplexStorage {
    unsigned capacityAndLocal;
    union {
        NiPoint3* heap;
        unsigned char localStorage[4 * sizeof(NiPoint3)];
    };
};

struct Simplex : SimplexStorage, BSTArrayBase {
    NiPoint3& operator[](unsigned i) {
        return (capacityAndLocal >> 31 ? reinterpret_cast<NiPoint3*>(localStorage) : heap)[i];
    }
};

extern void FUN_1409b3350(Simplex* simplex, unsigned first, unsigned count);

bool FUN_1408cc180(Simplex* simplex, NiPoint3& direction)
{
    bool containsOrigin = false;
    const NiPoint3 a = (*simplex)[simplex->size - 1];
    const NiPoint3 ao = -a;

    if (simplex->size == 4) {
        const NiPoint3& b = (*simplex)[2];
        const NiPoint3& c = (*simplex)[1];
        const NiPoint3& d = (*simplex)[0];
        const NiPoint3 ab = b - a;
        const NiPoint3 ac = c - a;
        const NiPoint3 ad = d - a;
        const NiPoint3 abc = ab.Cross(ac);
        const NiPoint3 acd = ac.Cross(ad);
        const NiPoint3 adb = ad.Cross(ab);

        bool outsideABC = abc.Dot(ao) > 0.0f;
        bool outsideACD = acd.Dot(ao) > 0.0f;
        bool outsideADB = adb.Dot(ao) > 0.0f;

        if (!outsideABC && !outsideACD && !outsideADB) {
            containsOrigin = true;
        } else if (outsideABC) {
            FUN_1409b3350(simplex, 0, 1);
            direction = abc;
            containsOrigin = FUN_1408cc180(simplex, direction);
        } else if (outsideACD) {
            FUN_1409b3350(simplex, 2, 1);
            direction = acd;
            containsOrigin = FUN_1408cc180(simplex, direction);
        } else if (outsideADB) {
            FUN_1409b3350(simplex, 1, 1);
            direction = adb;
            containsOrigin = FUN_1408cc180(simplex, direction);
        }
    } else if (simplex->size == 3) {
        const NiPoint3& b = (*simplex)[1];
        const NiPoint3& c = (*simplex)[0];
        const NiPoint3 ab = b - a;
        const NiPoint3 ac = c - a;
        const NiPoint3 abc = ab.Cross(ac);

        if (abc.Cross(ac).Dot(ao) > 0.0f) {
            if (ac.Dot(ao) > 0.0f) {
                FUN_1409b3350(simplex, 1, 1);
                direction = ac.Cross(ao).Cross(ac);
            } else if (ab.Dot(ao) > 0.0f) {
                FUN_1409b3350(simplex, 0, 1);
                direction = ab.Cross(ao).Cross(ab);
            } else {
                FUN_1409b3350(simplex, 0, 2);
                direction = ao;
            }
        } else if (ab.Cross(abc).Dot(ao) > 0.0f) {
            if (ab.Dot(ao) > 0.0f) {
                FUN_1409b3350(simplex, 0, 1);
                direction = ab.Cross(ao).Cross(ab);
            } else {
                FUN_1409b3350(simplex, 0, 2);
                direction = ao;
            }
        } else if (abc.Dot(ao) > 0.0f) {
            direction = abc;
        } else {
            NiPoint3& first = (*simplex)[1];
            NiPoint3& second = (*simplex)[0];
            NiPoint3 temp;
            temp = first;
            first = second;
            second = temp;
            direction = -abc;
        }
    } else {
        const NiPoint3 ab = (*simplex)[0] - a;
        if (ab.Dot(ao) > 0.0f) {
            direction = ab.Cross(ao).Cross(ab);
        } else {
            FUN_1409b3350(simplex, 0, 1);
            direction = ao;
        }
    }
    return containsOrigin;
}
}   // namespace f4m_1408cc180
