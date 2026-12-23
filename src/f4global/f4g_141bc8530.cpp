#include "f4_common.h"

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct SceneHeap {};

inline void* operator new[](size_t bytes, SceneHeap)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
}

struct Point3
{
    float x;
    float y;
    float z;
};

struct SceneTransform
{
    float rotation[3][4];
    Point3 translation;
    float scale;
};

struct SceneBound
{
    Point3 center;
    float radius;
};

struct VertexData
{
    const void* dispatch;
    uint32_t referenceCount;
    uint32_t objectFlags;
    uint16_t vertexCount;
    uint16_t activeVertexCount;
    SceneBound bounds;
    uint64_t vertexFlags;
    const Point3* vertices;
};

struct SceneGeometry
{
    const void* dispatch;
    uint32_t referenceCount;
    const char* name;
    void* controllers;
    void* extraData;
    void* parent;
    SceneTransform local;
    SceneTransform world;
    SceneBound worldBound;
    SceneTransform previousWorld;
    void* collisionObject;
    uint64_t flags;
    void* rendererState;
    uint64_t vertexDescription;
    void* shaderProperty;
    void* alphaProperty;
    const VertexData* data;

    Point3* FUN_141bc8530() const;
};

void FUN_141b8ff80(const SceneTransform& transform, uint16_t count,
                   const Point3* vertices, Point3* transformed);

Point3* SceneGeometry::FUN_141bc8530() const
{
    const uint16_t count = data->vertexCount;
    if (!count)
        return 0;

    const SceneHeap heap;
    Point3* transformed = new (heap) Point3[count];
    FUN_141b8ff80(world, data->vertexCount, data->vertices, transformed);
    return transformed;
}
