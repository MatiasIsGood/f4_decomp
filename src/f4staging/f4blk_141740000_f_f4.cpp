// src/f4staging/f4blk_141740000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14174fb40
namespace f4m_14174fb40 {
// src: PC_PDB_2019 0x14174fb40

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long DAT_145b02960;

struct hkMemoryAllocator14174fb40 {
    virtual void dtor_0() {}
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkMemoryRouter14174fb40 {
    char f00[0x58];
    hkMemoryAllocator14174fb40* m_heap; // 0x58
};

extern "C" void* DAT_14382a4d0[];

template <class T>
struct hkArray14174fb40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray14174fb40() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator14174fb40*)DAT_14382a4d0)->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

class hknpShapeManager {
public:
    struct MutableShapeInfo {
        char d[0x28];
        ~MutableShapeInfo();
    };

    hkArray14174fb40<MutableShapeInfo*> m_a00; // 0x00
    hkArray14174fb40<MutableShapeInfo*> m_a10; // 0x10

    ~hknpShapeManager();
};

hknpShapeManager::~hknpShapeManager() {
    int n0 = m_a00.m_size;
    for (int i = 0; i < n0; ++i) {
        MutableShapeInfo* p = m_a00.m_data[i];
        if (p) {
            p->~MutableShapeInfo();
            hkMemoryRouter14174fb40* router = (hkMemoryRouter14174fb40*)TlsGetValue(DAT_145b02960);
            router->m_heap->blockFree(p, 0x28);
        }
    }
    int n1 = m_a10.m_size;
    for (int i = 0; i < n1; ++i) {
        MutableShapeInfo* p = m_a10.m_data[i];
        if (p) {
            p->~MutableShapeInfo();
            hkMemoryRouter14174fb40* router = (hkMemoryRouter14174fb40*)TlsGetValue(DAT_145b02960);
            router->m_heap->blockFree(p, 0x28);
        }
    }
}
}   // namespace f4m_14174fb40

// @f4 0x14174fc90
namespace f4m_14174fc90 {
class hknpShape;
struct hknpBodyId {
    unsigned int m_value;
};

class hknpBody {
public:
    unsigned char m_motionAndBounds[0x48];
    const hknpShape* m_shape;
    unsigned char m_collisionProperties[0x10];
    hknpBodyId m_id;
};

class hknpShapeManager {
public:
    struct MutableShapeInfo {
        explicit MutableShapeInfo(hknpShapeManager* manager);
        void init(const hknpShape* shape);
        void* operator new(hk_size_t size)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
        }
        hknpShapeManager* m_manager;
        const hknpShape* m_shape;
        hkArray<hknpBodyId> m_bodyIds;
        void* m_next;
    };

    void registerBodyWithMutableShape(hknpBody& body);

private:
    int findMutableShape(const hknpShape* shape) const
    {
        const int numShapes = m_mutableShapes.getSize();
        for (int i = 0; i < numShapes; ++i) {
            if (m_mutableShapes[i]->m_shape == shape)
                return i;
        }
        return -1;
    }

    hkArray<MutableShapeInfo*> m_mutableShapes;
    hkArray<MutableShapeInfo*> m_freeMutableShapes;
};

// src: PC_PDB_2019 0x14174fc90
void hknpShapeManager::registerBodyWithMutableShape(hknpBody& body)
{
    int index = findMutableShape(body.m_shape);
    if (index == -1) {
        index = m_mutableShapes.getSize();
        if (m_freeMutableShapes.isEmpty()) {
            MutableShapeInfo* info = new MutableShapeInfo(this);
            m_mutableShapes.pushBack(info);
        } else {
            m_mutableShapes.pushBack(m_freeMutableShapes.back());
            m_freeMutableShapes.popBack();
        }
        m_mutableShapes[index]->init(body.m_shape);
    }
    m_mutableShapes[index]->m_bodyIds.pushBack(body.m_id);
}
}   // namespace f4m_14174fc90
