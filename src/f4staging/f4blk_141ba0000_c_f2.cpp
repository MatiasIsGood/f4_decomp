// src/f4staging/f4blk_141ba0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bac250
namespace f4m_141bac250 {
// src: FO3 base-plus-float equality reference; target helper and eleven scalar comparison offsets/order recovered independently.
struct Object{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;float field160;float field164;float field168;float field16c;float field170;float field174;float field178;float field17c;float field180;float field184;float field188;float field18c;float field190;float field194;bool FUN_141ba3ac0(Object*);bool FUN_141bac250(Object*);};
bool Object::FUN_141bac250(Object* other){if(!FUN_141ba3ac0(other))return false;if(field160==other->field160&&field164==other->field164&&field168==other->field168&&field16c==other->field16c&&field170==other->field170&&field174==other->field174&&field184==other->field184&&field188==other->field188&&field18c==other->field18c&&field190==other->field190&&field194==other->field194)return true;return false;}
}   // namespace f4m_141bac250

// @f4 0x141bace50
namespace f4m_141bace50 {
struct CameraPoint {
    float x, y, z;

    CameraPoint(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
    CameraPoint() {}
    CameraPoint operator+(const CameraPoint& p) const {
        return CameraPoint(x + p.x, y + p.y, z + p.z);
    }
    CameraPoint operator-(const CameraPoint& p) const {
        return CameraPoint(x - p.x, y - p.y, z - p.z);
    }
    CameraPoint& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    float dot(const CameraPoint& p) const {
        return x * p.x + y * p.y + z * p.z;
    }
};

struct CameraRow {
    float value[4];

    void direction(CameraPoint& p) const {
        p.x = value[0];
        p.y = value[1];
        p.z = value[2];
    }

    float evaluate(const CameraPoint& point) const {
        return value[0] * point.x + value[1] * point.y +
               value[2] * point.z + value[3];
    }
};

struct CameraSphere {
    CameraPoint center;
    float radius;
};

struct CameraProjection {
    unsigned char sceneObject[0x70];
    CameraRow forward, up, right;
    CameraPoint translation;
    unsigned char sceneState[0x120 - 0xac];
    CameraRow matrix[4];
    float left, rightEdge, top, bottom, nearDepth, farDepth;
    bool orthographic;
};

void FUN_141bace50(const CameraProjection& camera, const CameraSphere& bound,
                   CameraPoint& lower, CameraPoint& upper, float tolerance)
{
    const float radius = bound.radius;
    const CameraPoint center = bound.center;
    const CameraPoint delta = center - camera.translation;
    const float nearDepth = camera.nearDepth;
    const float reciprocal = 1.0f / (camera.farDepth - nearDepth);
    CameraPoint forward;
    camera.forward.direction(forward);
    const float depth = delta.dot(forward) - nearDepth;
    if (camera.orthographic) {
        lower.z = 0.0f;
        upper.z = 0.0f;
    } else {
        lower.z = (depth - radius) * reciprocal;
        upper.z = (depth + radius) * reciprocal;
    }

    auto clip = [](float& low, float& high, float minimum) {
        if (low < minimum) {
            low = minimum;
            if (high < minimum)
                high = minimum;
            else if (high > 1.0f)
                high = 1.0f;
        } else if (high > 1.0f) {
            high = 1.0f;
            if (low > 1.0f)
                low = 1.0f;
        }
    };
    auto project = [&](const CameraPoint& point, unsigned row, float& screen) {
        float w = camera.matrix[3].evaluate(point);
        if (w > tolerance) {
            screen = camera.matrix[row].evaluate(point) / w;
            return true;
        }
        return false;
    };
    CameraPoint horizontal;
    camera.right.direction(horizontal);
    horizontal *= radius;
    if (project(center - horizontal, 0, lower.x) &&
        project(center + horizontal, 0, upper.x)) {
        CameraPoint vertical;
        camera.up.direction(vertical);
        vertical *= radius;
        if (project(center - vertical, 1, lower.y) &&
            project(center + vertical, 1, upper.y)) {
            clip(lower.x, upper.x, -1.0f);
            clip(lower.y, upper.y, -1.0f);
            clip(lower.z, upper.z, 0.0f);
            return;
        }
    }
    lower.x = lower.y = -1.0f;
    upper.y = upper.x = 1.0f;
    clip(lower.z, upper.z, 0.0f);
}
}   // namespace f4m_141bace50
