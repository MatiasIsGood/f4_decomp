// src/f4staging/f4blk_141cf0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <cmath>

// @f4 0x141cf1450
namespace f4m_141cf1450 {
class __declspec(align(16)) NiPlane {
public:
    NiPlane(const NiPoint3& first, const NiPoint3& second, const NiPoint3& third);

    float Distance(const NiPoint3& point) const
    {
        return (normal.x * point.x + normal.y * point.y + normal.z * point.z) - constant;
    }

private:
    NiPoint3 normal;
    float constant;
};

class NiFrustumPlanes {
public:
    void SetActivePlanes(unsigned int flags) { activePlanes = flags; }
    enum { AllPlanes = 0x3f };

private:
    NiPlane planes[6];
    unsigned int activePlanes;
    unsigned int basePlaneStates;
};

class BSOcclusionPlane {
public:
    void GetVertices(NiPoint3* vertices);
    void GetFrustumPlanes(const NiPoint3& eye, NiFrustumPlanes& planes);
};

class BSPortal : public BSOcclusionPlane {};
class NiCamera;
namespace BSCoreUtils { struct BSCPUFeatures; }

class NiFrustumPlanesArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    NiFrustumPlanes& operator[](unsigned int index)
    {
        return static_cast<NiFrustumPlanes*>(data)[index];
    }
};

struct BSCompoundFrustum_FunctionOp {
    enum { Portal = 7 };
    int code;
    unsigned int argument1;
    unsigned int argument2;
};

class BSCompoundFrustum_FunctionOpArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    BSCompoundFrustum_FunctionOp& operator[](unsigned int index)
    {
        return static_cast<BSCompoundFrustum_FunctionOp*>(data)[index];
    }
};

class BSCompoundFrustum {
public:
    void AddPortal(BSPortal* portal, bool reverse);

private:
    NiFrustumPlanesArray planeSets;
    BSCompoundFrustum_FunctionOpArray operations;
    NiFrustumPlanes cameraPlanes;
    NiPoint3 cameraPosition;
    const NiCamera* camera;
    const BSCoreUtils::BSCPUFeatures* cpuFeatures;
    int planeSetCount;
    int operationCount;
};

// src: PC_PDB_2019 0x141cf1450
void BSCompoundFrustum::AddPortal(BSPortal* portal, bool)
{
    if (operationCount + 2 >= static_cast<int>(operations.size))
        operations.SetSize(operations.size + 10);
    if (planeSetCount + 1 >= static_cast<int>(planeSets.size))
        planeSets.SetSize(planeSets.size + 4);

    NiPoint3 vertices[4];
    portal->GetVertices(vertices);
    const NiPlane plane(vertices[0], vertices[1], vertices[2]);

    operations[operationCount].code = BSCompoundFrustum_FunctionOp::Portal;
    ++operationCount;
    operations[operationCount].code = planeSetCount;
    ++operationCount;

    portal->GetFrustumPlanes(cameraPosition, planeSets[planeSetCount]);
    if (std::fabs(plane.Distance(cameraPosition)) > 5.0f)
        planeSets[planeSetCount].SetActivePlanes(NiFrustumPlanes::AllPlanes);
    else
        planeSets[planeSetCount].SetActivePlanes(0);
    ++planeSetCount;
}
}   // namespace f4m_141cf1450

// @f4 0x141cf1780
namespace f4m_141cf1780 {
// src: F03 GeometryCommands::FUN_00aa8910; FO4 layouts and call bindings independently reconstructed.
struct GeometryPoint{float x,y,z;GeometryPoint(){}};
// Unknown plane name: address of its three-point constructor retained as the type placeholder.
struct Ctor_FUN_141baad10{GeometryPoint normal;float distance;Ctor_FUN_141baad10(){FUN_141baac60();}Ctor_FUN_141baad10(const GeometryPoint*,const GeometryPoint*,const GeometryPoint*);void FUN_141baac60();int ClassifyPoint(const GeometryPoint* point){float value=normal.x*point->x+normal.y*point->y+normal.z*point->z-distance;if(value<0.0f)return 2;else if(value>0.0f)return 1;else return 0;}};
struct __declspec(align(16)) Record{Ctor_FUN_141baad10 planes[6];unsigned flags,otherFlags;Record():flags(0x3f),otherFlags(0x3f){}__forceinline void ClearPlane(int bit){flags&=~(1<<bit);}};
struct Elem0C{int a,b,c;};
struct CommandPolygon{unsigned long long field0;unsigned long long field8;unsigned long long field10;unsigned long long field18;unsigned long long field20;unsigned long long field28;unsigned long long field30;unsigned long long field38;unsigned long long field40;unsigned long long field48;int type;unsigned field54;unsigned long long field58;unsigned long long field60;unsigned long long field68;unsigned long long field70;unsigned long long field78;unsigned long long field80;unsigned long long field88;unsigned long long field90;unsigned long long field98;unsigned long long fielda0;unsigned long long fielda8;unsigned long long fieldb0;unsigned long long fieldb8;unsigned long long fieldc0;unsigned long long fieldc8;unsigned long long fieldd0;unsigned long long fieldd8;unsigned long long fielde0;unsigned long long fielde8;unsigned long long fieldf0;unsigned long long fieldf8;unsigned long long field100;unsigned long long field108;CommandPolygon* neighbors[4];int FUN_141ccaf40();void FUN_141cca3b0(const GeometryPoint&,Record*);void FUN_141cc9fa0(GeometryPoint*);__forceinline CommandPolygon* NeighborAt(int i)const{return neighbors[i];}__forceinline int GetType()const{return type;}__forceinline int SideIndex()const{return neighbors[1]?1:3;}__forceinline int EndIndex()const{return neighbors[0]?0:2;}};
struct CommandRecords{Record* data;void* field8;int capacity,field14;void FUN_141cf33c0(int);__forceinline int GetCapacity()const{return capacity;}__forceinline Record& operator[](unsigned i){return data[i];}};
struct CommandArray{Elem0C* data;void* field8;int capacity,field14;void FUN_141cf3330(int);__forceinline int GetCapacity()const{return capacity;}__forceinline Elem0C& operator[](unsigned i){return data[i];}};
struct GeometryCommands{CommandRecords records;CommandArray commands;unsigned long long field30;unsigned long long field38;unsigned long long field40;unsigned long long field48;unsigned long long field50;unsigned long long field58;unsigned long long field60;unsigned long long field68;unsigned long long field70;unsigned long long field78;unsigned long long field80;unsigned long long field88;unsigned long long field90;unsigned long long field98;GeometryPoint origin;unsigned fieldac;void* fieldb0;void* fieldb8;int recordCount,commandCount;void FUN_141cf1780(CommandPolygon*);};
void GeometryCommands::FUN_141cf1780(CommandPolygon* polygon)
{
    int type = polygon->FUN_141ccaf40();
    CommandPolygon* neighborTriangleA =
        type == 1 ? polygon->NeighborAt(polygon->SideIndex()) : polygon->NeighborAt(polygon->EndIndex());
    bool kA1_1 = false;
    int side = 0;
    if (neighborTriangleA)
    {
        GeometryPoint verticesCheck2[4];
        Record record2_2;
        polygon->FUN_141cca3b0(origin, &record2_2);
        polygon->FUN_141cc9fa0(verticesCheck2);
        Ctor_FUN_141baad10 plane4(&verticesCheck2[0], &verticesCheck2[1], &verticesCheck2[2]);
        side = plane4.ClassifyPoint(&origin);
        neighborTriangleA->FUN_141cca3b0(origin, &record2_2);
        neighborTriangleA->FUN_141cc9fa0(verticesCheck2);
        plane4 = Ctor_FUN_141baad10(&verticesCheck2[0], &verticesCheck2[1], &verticesCheck2[2]);
        kA1_1 = side == plane4.ClassifyPoint(&origin);
    }
    if ((neighborTriangleA && neighborTriangleA->GetType() != 1) || !kA1_1)
    {
        if (commandCount + 2 >= commands.GetCapacity())
        {
            commands.FUN_141cf3330(commands.GetCapacity() + 10);
        }
        if (recordCount + 1 >= records.GetCapacity())
            records.FUN_141cf33c0(records.GetCapacity() + 4);
        commands[commandCount].a = 8;
        ++commandCount;
        commands[commandCount].a = recordCount;
        ++commandCount;
        polygon->FUN_141cca3b0(origin, &records[recordCount]);
        ++recordCount;
        return;
    }
    switch (type)
    {
    case 0: {
        if (commandCount + 2 >= commands.GetCapacity())
        {
            commands.FUN_141cf3330(commands.GetCapacity() + 10);
        }
        if (recordCount + 1 >= records.GetCapacity())
            records.FUN_141cf33c0(records.GetCapacity() + 4);
        commands[commandCount].a = 8;
        ++commandCount;
        commands[commandCount].a = recordCount;
        ++commandCount;
        polygon->FUN_141cca3b0(origin, &records[recordCount]);
        ++recordCount;
        return;
        break;
    }
    case 1: {
        if (commandCount + 12 >= commands.GetCapacity())
        {
            commands.FUN_141cf3330(commands.GetCapacity() + 12);
        }
        if (recordCount + 4 >= records.GetCapacity())
            records.FUN_141cf33c0(records.GetCapacity() + 4);
        commands[commandCount++].a = 4;
        commands[commandCount++].a = 8;
        commands[commandCount++].a = recordCount;
        commands[commandCount++].a = 8;
        commands[commandCount++].a = recordCount + 1;
        commands[commandCount++].a = 5;
        commands[commandCount++].a = 8;
        commands[commandCount++].a = recordCount + 2;
        commands[commandCount++].a = 8;
        commands[commandCount++].a = recordCount + 3;
        commands[commandCount++].a = 6;
        commands[commandCount++].a = 6;
        polygon->FUN_141cca3b0(origin, &records[recordCount]);
        polygon->FUN_141cca3b0(origin, &records[recordCount + 2]);
        int index1 = polygon->neighbors[1] ? 1 : 3;
        int kA114_2 = 0;
        side = 1;
        if (index1 == 1)
            kA114_2 = side == 1 ? 2 : 3;
        else
            kA114_2 = side == 1 ? 3 : 5;
        records[recordCount + 2].ClearPlane(kA114_2);
        CommandPolygon* adjacent3 = polygon->neighbors[index1];
        adjacent3->FUN_141cca3b0(origin, &records[recordCount + 1]);
        adjacent3->FUN_141cca3b0(origin, &records[recordCount + 3]);
        if (index1 == 1)
            kA114_2 = kA114_2 == 2 ? 3 : 2;
        else
            kA114_2 = kA114_2 == 4 ? 5 : 4;
        records[recordCount + 3].ClearPlane(kA114_2);
        recordCount += 4;
        break;
    }
    }
}
}   // namespace f4m_141cf1780
