// src/f4staging/f4blk_141c00000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c062f0
namespace f4m_141c062f0 {
struct SweepPoint {
    float x, y, z;

    SweepPoint(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    SweepPoint(const SweepPoint &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    SweepPoint &operator=(const SweepPoint &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    float dot(const SweepPoint &b) const { return x * b.x + y * b.y + z * b.z; }
    void operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
    }
    void operator+=(const SweepPoint &b) {
        x += b.x;
        y += b.y;
        z += b.z;
    }
};

int FUN_141c062f0(float duration, const SweepPoint &normal, float constant, const SweepPoint &velocity,
                  const SweepPoint &a, const SweepPoint &b, float &firstTime, SweepPoint &firstPoint,
                  float &lastTime, SweepPoint &lastPoint) {
    const float startTime = 0.0f;
    const float endTime = duration;
    const float interval = endTime - startTime;
    SweepPoint aStartPosition = velocity;
    aStartPosition *= startTime;
    aStartPosition += a;
    const float aStart = normal.dot(aStartPosition) - constant;

    SweepPoint bStartPosition = velocity;
    bStartPosition *= startTime;
    bStartPosition += b;
    const float bStart = normal.dot(bStartPosition) - constant;

    SweepPoint aEndPosition = velocity;
    aEndPosition *= interval;
    aEndPosition += a;
    const float aEnd = normal.dot(aEndPosition) - constant;

    SweepPoint bEndPosition = velocity;
    bEndPosition *= interval;
    bEndPosition += b;
    const float bEnd = normal.dot(bEndPosition) - constant;

    int haveFirstContact = 0;

    if (aStart * bStart <= 0.0f) {
        if (aStart == 0.0f && bStart == 0.0f) {
            firstTime = 0.0f;
            lastTime = 0.0f;
            firstPoint = velocity;
            firstPoint *= firstTime;
            firstPoint += a;
            lastPoint = velocity;
            lastPoint *= lastTime;
            lastPoint += b;
            return 1;
        }
        firstTime = 0.0f;
        float fraction = aStart / (aStart - bStart);
        SweepPoint end = b;
        firstPoint = a;
        firstPoint *= 1.0f - fraction;
        end *= fraction;
        firstPoint += end;
        end = velocity;
        end *= firstTime;
        firstPoint += end;
        haveFirstContact = 1;
    }

    if (aStart * aEnd <= 0.0f) {
        if (aStart == 0.0f && aEnd == 0.0f) {
            firstTime = 0.0f;
            lastTime = endTime;
            firstPoint = velocity;
            firstPoint *= firstTime;
            firstPoint += a;
            lastPoint = velocity;
            lastPoint *= lastTime;
            lastPoint += a;
            return 1;
        }
        float time = duration * aStart / (aStart - aEnd);
        SweepPoint point = velocity;
        point *= time;
        point += a;
        if (haveFirstContact) {
            lastTime = time;
            lastPoint = point;
            if (firstTime > lastTime) {
                float savedTime = firstTime;
                firstTime = lastTime;
                lastTime = savedTime;
                SweepPoint savedPoint = firstPoint;
                firstPoint = lastPoint;
                lastPoint = savedPoint;
            }
            return 1;
        }
        firstTime = time;
        firstPoint = point;
        haveFirstContact = 1;
    }

    if (bStart * bEnd <= 0.0f) {
        if (bStart == 0.0f && bEnd == 0.0f) {
            firstTime = 0.0f;
            lastTime = endTime;
            firstPoint = velocity;
            firstPoint *= firstTime;
            firstPoint += b;
            lastPoint = velocity;
            lastPoint *= lastTime;
            lastPoint += b;
            return 1;
        }
        float time = duration * bStart / (bStart - bEnd);
        SweepPoint point = velocity;
        point *= time;
        point += b;
        if (haveFirstContact) {
            lastTime = time;
            lastPoint = point;
            if (firstTime > lastTime) {
                float savedTime = firstTime;
                firstTime = lastTime;
                lastTime = savedTime;
                SweepPoint savedPoint = firstPoint;
                firstPoint = lastPoint;
                lastPoint = savedPoint;
            }
            return 1;
        }
        firstTime = time;
        firstPoint = point;
        haveFirstContact = 1;
    }

    if (aEnd * bEnd <= 0.0f) {
        if (aEnd == 0.0f && bEnd == 0.0f) {
            firstTime = endTime;
            lastTime = endTime;
            firstPoint = velocity;
            firstPoint *= firstTime;
            firstPoint += a;
            lastPoint = velocity;
            lastPoint *= lastTime;
            lastPoint += b;
            return 1;
        }
        float time = endTime;
        float fraction = aEnd / (aEnd - bEnd);
        SweepPoint motion = velocity;
        SweepPoint point = a;
        point *= (1.0f - fraction);
        motion *= time;
        point += motion;
        SweepPoint end = b;
        end *= fraction;
        point += end;
        if (haveFirstContact) {
            lastTime = time;
            lastPoint = point;
            if (firstTime > lastTime) {
                float savedTime = firstTime;
                firstTime = lastTime;
                lastTime = savedTime;
                SweepPoint savedPoint = firstPoint;
                firstPoint = lastPoint;
                lastPoint = savedPoint;
            }
            return 1;
        }
        firstTime = time;
        firstPoint = point;
        haveFirstContact = 1;
    }
    if (haveFirstContact) {
        lastTime = firstTime;
        lastPoint = firstPoint;
        return 1;
    }
    return 0;
}
}   // namespace f4m_141c062f0
