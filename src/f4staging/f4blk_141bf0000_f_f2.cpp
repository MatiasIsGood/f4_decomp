// src/f4staging/f4blk_141bf0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141bff550
namespace f4m_141bff550 {
struct SegmentVector {
    float x, y, z;

    SegmentVector(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    float dot(const SegmentVector &rhs) const {
        const float xProduct = x * rhs.x;
        return xProduct + y * rhs.y + z * rhs.z;
    }

    SegmentVector cross(const SegmentVector &rhs) const {
        return SegmentVector(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z, x * rhs.y - y * rhs.x);
    }

    float squared() const {
        const float xSquared = x * x;
        const float ySquared = y * y;
        return xSquared + ySquared + z * z;
    }
};

struct Segment {
    SegmentVector origin, direction;
};

float FUN_141bff550(const Segment &first, const Segment &second, float &s, float &t) {
    SegmentVector offset = first.origin;
    offset.x -= second.origin.x;
    offset.y -= second.origin.y;
    offset.z -= second.origin.z;

    // Coefficients of the squared distance between points at parameters s and t.
    const float a00 = first.direction.squared();
    const float a01 = -first.direction.dot(second.direction);
    const float a11 = second.direction.squared();
    const float b0 = offset.dot(first.direction);
    const float b1 = -offset.dot(second.direction);
    const float c = offset.squared();
    const float det = fabsf(a00 * a11 - a01 * a01);

    // Nonparallel segments have a unique minimum before clamping to the endpoints.
    if (first.direction.cross(second.direction).squared() > 1e-6f) {
        s = a01 * b1 - a11 * b0;
        t = a01 * b0 - a00 * b1;
        if (s >= 0.0f) {
            if (s <= det) {
                if (t >= 0.0f) {
                    if (t <= det) {
                        const float invDet = 1.0f / det;
                        s *= invDet;
                        t *= invDet;
                        return fabsf(s * (a00 * s + a01 * t + 2.0f * b0) +
                                     t * (a01 * s + a11 * t + 2.0f * b1) + c);
                    }
                    t = 1.0f;
                    const float tmp = a01 + b0;
                    if (tmp >= 0.0f) {
                        s = 0.0f;
                        return fabsf(a11 + 2.0f * b1 + c);
                    } else if (-tmp >= a00) {
                        s = 1.0f;
                        return fabsf(a00 + a11 + c + 2.0f * (tmp + b1));
                    }
                    s = -tmp / a00;
                    return fabsf(s * tmp + a11 + 2.0f * b1 + c);
                } else {
                    t = 0.0f;
                    if (b0 >= 0.0f) {
                        s = 0.0f;
                        return fabsf(c);
                    } else if (-b0 >= a00) {
                        s = 1.0f;
                        return fabsf(a00 + 2.0f * b0 + c);
                    }
                    s = -b0 / a00;
                    return fabsf(b0 * s + c);
                }
            } else if (t >= 0.0f) {
                if (t <= det) {
                    s = 1.0f;
                    const float tmp = a01 + b1;
                    if (tmp >= 0.0f) {
                        t = 0.0f;
                        return fabsf(a00 + 2.0f * b0 + c);
                    } else if (-tmp >= a11) {
                        t = 1.0f;
                        return fabsf(a00 + a11 + c + 2.0f * (tmp + b0));
                    }
                    t = -tmp / a11;
                    return fabsf(t * tmp + a00 + 2.0f * b0 + c);
                } else {
                    float tmp = a01 + b0;
                    if (-tmp <= a00) {
                        t = 1.0f;
                        if (tmp >= 0.0f) {
                            s = 0.0f;
                            return fabsf(a11 + 2.0f * b1 + c);
                        }
                        s = -tmp / a00;
                        return fabsf(s * tmp + a11 + 2.0f * b1 + c);
                    } else {
                        s = 1.0f;
                        tmp = a01 + b1;
                        if (-tmp >= a11) {
                            t = 1.0f;
                            return fabsf(a00 + a11 + c + 2.0f * (tmp + b0));
                        } else if (tmp > 0.0f) {
                            t = 0.0f;
                            return fabsf(a00 + 2.0f * b0 + c);
                        }
                        t = -tmp / a11;
                        return fabsf(t * tmp + a00 + 2.0f * b0 + c);
                    }
                }
            } else if (-b0 < a00) {
                t = 0.0f;
                if (b0 >= 0.0f) {
                    s = 0.0f;
                    return fabsf(c);
                }
                s = -b0 / a00;
                return fabsf(b0 * s + c);
            } else {
                s = 1.0f;
                const float tmp = a01 + b1;
                if (tmp >= 0.0f) {
                    t = 0.0f;
                    return fabsf(a00 + 2.0f * b0 + c);
                } else if (-tmp >= a11) {
                    t = 1.0f;
                    return fabsf(a00 + a11 + c + 2.0f * (tmp + b0));
                }
                t = -tmp / a11;
                return fabsf(t * tmp + a00 + 2.0f * b0 + c);
            }
        } else if (t >= 0.0f) {
            if (t <= det) {
                s = 0.0f;
                if (b1 >= 0.0f) {
                    t = 0.0f;
                    return fabsf(c);
                } else if (-b1 >= a11) {
                    t = 1.0f;
                    return fabsf(a11 + 2.0f * b1 + c);
                }
                t = -b1 / a11;
                return fabsf(b1 * t + c);
            } else {
                const float tmp = a01 + b0;
                if (tmp < 0.0f) {
                    t = 1.0f;
                    if (-tmp >= a00) {
                        s = 1.0f;
                        return fabsf(a00 + a11 + c + 2.0f * (tmp + b1));
                    }
                    s = -tmp / a00;
                    return fabsf(s * tmp + a11 + 2.0f * b1 + c);
                } else {
                    s = 0.0f;
                    if (a11 + b1 <= 0.0f) {
                        t = 1.0f;
                        return fabsf(a11 + 2.0f * b1 + c);
                    } else if (b1 >= 0.0f) {
                        t = 0.0f;
                        return fabsf(c);
                    }
                    t = -b1 / a11;
                    return fabsf(b1 * t + c);
                }
            }
        } else if (b0 < 0.0f) {
            t = 0.0f;
            if (-b0 >= a00) {
                s = 1.0f;
                return fabsf(a00 + 2.0f * b0 + c);
            }
            s = -b0 / a00;
            return fabsf(b0 * s + c);
        } else {
            s = 0.0f;
            if (b1 >= 0.0f) {
                t = 0.0f;
                return fabsf(c);
            } else if (-b1 >= a11) {
                t = 1.0f;
                return fabsf(a11 + 2.0f * b1 + c);
            }
            t = -b1 / a11;
            return fabsf(b1 * t + c);
        }
    } else if (a01 > 0.0f) {
        if (b0 >= 0.0f) {
            s = 0.0f;
            t = 0.0f;
            return fabsf(c);
        } else if (-b0 <= a00) {
            s = -b0 / a00;
            t = 0.0f;
            return fabsf(b0 * s + c);
        }
        s = 1.0f;
        const float tmp = a00 + b0;
        if (-tmp >= a01) {
            t = 1.0f;
            return fabsf(a00 + a11 + c + 2.0f * (a01 + b0 + b1));
        }
        t = -tmp / a01;
        return fabsf(a00 + 2.0f * b0 + c + t * (a11 * t + 2.0f * (a01 + b1)));
    } else if (-b0 >= a00) {
        s = 1.0f;
        t = 0.0f;
        return fabsf(a00 + 2.0f * b0 + c);
    } else if (b0 <= 0.0f) {
        s = -b0 / a00;
        t = 0.0f;
        return fabsf(b0 * s + c);
    }
    s = 0.0f;
    if (b0 >= -a01) {
        t = 1.0f;
        return fabsf(a11 + 2.0f * b1 + c);
    }
    t = -b0 / a01;
    return fabsf(t * (a11 * t + 2.0f * b1) + c);
}
}   // namespace f4m_141bff550
