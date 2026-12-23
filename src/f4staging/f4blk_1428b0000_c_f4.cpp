// src/f4staging/f4blk_1428b0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x1428bcdf0
namespace f4m_1428bcdf0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


extern __declspec(thread) unsigned int DAT_146a8c9c0;
class NiCloningProcess;
class MemoryContext {
public:
    explicit MemoryContext(unsigned int current) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = current; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
private:
    unsigned int previous;
};

class NiObject : public NiRefObject {};

template<class Storage> struct NiTFlags {
    Storage bits;
    void Set(Storage mask) { bits |= mask; }
};
struct NiTransform {
    __declspec(align(16)) float rotation[3][4];
    float translation[3];
    float scale;
};
struct NiBound { float center[3], radius; };
class NiObjectNET : public NiObject {
public:
    const char* name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extra;
};
class NiAVObject : public NiObjectNET {
public:
    class NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    class NiCollisionObject* collisionObject;
    NiTFlags<uint64_t> flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    void CopyMembers(BSTriShape* clone, NiCloningProcess& process);
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSMeshLODTriShape : public BSTriShape {
public:
    BSMeshLODTriShape() {
        type = 5;
        flags.Set(0x1000);
        for (unsigned int i = 0; i < 3; ++i)
            uiNumPrimitivesA[i] = 0;
    }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    virtual ~BSMeshLODTriShape();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton()->Allocate(size, 16, true); }
    unsigned int uiNumPrimitivesA[3];
};

// src: PC_PDB_2019 0x1428bcdf0
NiObject* BSMeshLODTriShape::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(0x3B);
    BSMeshLODTriShape* clone = new BSMeshLODTriShape();
    CopyMembers(clone, kCloning);
    for (unsigned int i = 0; i < 3; ++i)
        clone->uiNumPrimitivesA[i] = uiNumPrimitivesA[i];
    return clone;
}
}   // namespace f4m_1428bcdf0
