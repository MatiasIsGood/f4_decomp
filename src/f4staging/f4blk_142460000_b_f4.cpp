// src/f4staging/f4blk_142460000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14246b670
namespace f4m_14246b670 {
namespace Scaleform {
class RefCountVImpl {
public:
    void FUN_14210ec90();   // RefCountVImpl::Release
};
class RefCountNTSImpl {
public:
    void Release() const;
};
namespace Render {
class Mesh : public RefCountVImpl {
};
class MeshKey {
public:
    void Release();
};
class VertexBase {
public:
    uint64_t pad[2];
};
class VertexRef {
public:
    virtual ~VertexRef();
    virtual void AddRef();
    virtual void Release();
};
struct TextVertexData {
    VertexBase kBase;     // 00
    VertexRef kRef;       // 10
};
struct VertexDataPtr {
    ~VertexDataPtr() { if (pObject) pObject->kRef.Release(); }
    TextVertexData* pObject;
};
class TextFill : public RefCountNTSImpl {
};
class MatrixPoolImpl {
public:
    struct DataHeader {
        void Release();
    };
    struct EntryHandle {
        DataHeader* pHeader;
    };
};
extern MatrixPoolImpl::EntryHandle DAT_143873020;   // MatrixPoolImpl::HMatrix::NullHandle

struct HMatrix {
    ~HMatrix() {
        if (pHandle != &DAT_143873020)
            pHandle->pHeader->Release();
    }
    MatrixPoolImpl::EntryHandle* pHandle;
};

struct MeshPtr {
    ~MeshPtr() { if (pObject) pObject->FUN_14210ec90(); }
    Mesh* pObject;
};
template <class T>
struct Ptr {
    ~Ptr() { if (pObject) pObject->Release(); }
    T* pObject;
};

enum TextLayerType {};

struct TextMeshLayer {
    TextLayerType Type;            // 00
    unsigned Start;                // 04
    unsigned Count;                // 08
    MeshPtr pMesh;                 // 10
    Ptr<MeshKey> pMeshKey;         // 18
    VertexDataPtr pData;           // 20
    HMatrix M;                     // 28
    Ptr<TextFill> pFill;           // 30
    uint64_t pad38;
};
}

template <class T>
class ConstructorMov {
public:
    static void DestructArray(T* p, size_t count);
};
}

// src: PC_PDB_2019 0x14246b670
template <>
void Scaleform::ConstructorMov<Scaleform::Render::TextMeshLayer>::DestructArray(Scaleform::Render::TextMeshLayer* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p)
        p->~TextMeshLayer();
}
}   // namespace f4m_14246b670
