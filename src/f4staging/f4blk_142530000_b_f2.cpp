// src/f4staging/f4blk_142530000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x14253b780
namespace f4m_14253b780 {
struct PathVector {
    float x, y, z;
    PathVector() {}
    PathVector(float x, float y, float z) : x(x), y(y), z(z) {}
    PathVector(const PathVector& v) : x(v.x), y(v.y), z(v.z) {}
    PathVector operator-(const PathVector& v) const { return PathVector(x-v.x, y-v.y, z-v.z); }
    PathVector operator+(const PathVector& v) const { return PathVector(x+v.x, y+v.y, z+v.z); }
    float squaredLength() const { return y*y + x*x + z*z; }
    float dot(const PathVector& v) const { return x*v.x + y*v.y + z*v.z; }
};
struct MovingObstacle {
    PathVector position;
    float radius;
    PathVector velocity;
    void FUN_142563bb0();
    bool FUN_142563bc0(const PathVector&, const PathVector&, float&, float&) const;
};
struct ObstaclePage {
    MovingObstacle obstacles[32];
    ObstaclePage* next;
};
struct ObstacleIterator {
    const MovingObstacle* item;
    const ObstaclePage* page;
    ObstacleIterator(const MovingObstacle* p, const ObstaclePage* b) : item(p), page(b) {}
    void advance() {
        ++item;
        if (item >= page->obstacles + 32) {
            page = page->next;
            if (page) item = page->obstacles;
        }
    }
};
struct ObstacleList {
    void* allocator;
    ObstaclePage* firstPage;
    ObstaclePage** tailLink;
    ObstaclePage* lastPage;
    ObstaclePage* sparePages;
    MovingObstacle* finish;
    MovingObstacle* first;

    ObstacleIterator end() const {
        const MovingObstacle* p = finish;
        if (lastPage && p >= lastPage->obstacles + 32 && lastPage->next) p = lastPage->next->obstacles;
        return ObstacleIterator(p, 0);
    }
    ObstacleIterator begin() const {
        return first == finish ? end() : ObstacleIterator(firstPage ? first : 0, firstPage);
    }
};
extern float DAT_1438a92fc;
bool FUN_14253b780(const ObstacleList& obstacles, const PathVector& position,
                   const PathVector& velocity, bool movingOnly, float& time) {
    float earliest = FLT_MAX;
    bool clear = true;
    for (ObstacleIterator it = obstacles.begin(), end = obstacles.end(); it.item != end.item; it.advance()) {
        MovingObstacle obstacle = *it.item;
        float entry = FLT_MAX, exit = FLT_MAX;
        if ((!movingOnly || obstacle.velocity.squaredLength() >= DAT_1438a92fc) &&
            !obstacle.FUN_142563bc0(position, velocity, entry, exit)) {
            if (entry <= 0.0f) {
                if ((obstacle.velocity + velocity).dot(obstacle.position - position) > 0.0f) {
                    clear = false;
                    earliest = 0.0f;
                }
            } else if (entry < earliest) {
                clear = false;
                earliest = entry;
            }
        }
        if (earliest <= 0.0f) {
            obstacle.FUN_142563bb0();
            break;
        }
        obstacle.FUN_142563bb0();
    }
    if (!clear) time = earliest;
    return clear;
}
}   // namespace f4m_14253b780
