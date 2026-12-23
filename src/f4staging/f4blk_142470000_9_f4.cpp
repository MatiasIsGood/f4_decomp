// src/f4staging/f4blk_142470000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142479220
namespace f4m_142479220 {
namespace Scaleform {
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

private:
    unsigned RefCount;
};

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

template<class T> class Ptr {
    T* pObject;

public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    void Clear() {
        if (pObject)
            pObject->Release();
        pObject = nullptr;
    }
};

namespace Render {
class BundleEntry;

namespace MatrixPoolImpl {
struct DataHeader { void Release(); };
struct EntryHandle { DataHeader* pHeader; };
extern "C" EntryHandle DAT_143873020;

class HMatrix {
    EntryHandle* pHandle;

public:
    ~HMatrix() {
        if (pHandle != &DAT_143873020)
            pHandle->pHeader->Release();
    }
    bool operator==(const HMatrix& other) const { return pHandle == other.pHandle; }
};
}

class TextMeshProvider {
    unsigned char MeshState[0x20];
    unsigned Flags;

public:
    bool HasMask() const { return ((Flags >> 8) & 1) != 0; }
};

extern "C" void FUN_14246c720(const TextMeshProvider*, MatrixPoolImpl::HMatrix*);

class TreeCacheText {
public:
    TextMeshProvider* GetMeshProvider();
};

class BundleEntry {
    unsigned char SortState[0x38];

public:
    TreeCacheText* pSourceNode;
};

struct TextLayerPrimitive {
    unsigned char PrimitiveState[0x48];
    unsigned MeshCount;

    bool RemoveEntry(BundleEntry* entry);
};

template<class T, int Reserve> class ArrayReserveLH_Mov {
    size_t Size;
    union {
        T* Heap;
        unsigned char Local[sizeof(T) * Reserve];
    };

public:
    size_t GetSize() const { return Size; }
    T& operator[](size_t index) { return (Size > Reserve ? Heap : reinterpret_cast<T*>(Local))[index]; }
    void RemoveAt(size_t index);
};

class MaskPrimitive : public RefCountVImpl {
    unsigned char MaskState[8];
    MatrixPoolImpl::HMatrix* MaskAreas;
    size_t AreaCount;

public:
    size_t GetAreaCount() const { return AreaCount; }
    void Remove(size_t index, size_t count);
    void Remove(const MatrixPoolImpl::HMatrix& area) {
        const size_t count = AreaCount;
        const MatrixPoolImpl::HMatrix* areas = MaskAreas;
        for (size_t index = 0; index < count; ++index) {
            if (areas[index] == area) {
                Remove(index, 1);
                break;
            }
        }
    }
};

class TextPrimitiveBundle {
    unsigned char BundleState[0x40];
    ArrayReserveLH_Mov<Ptr<TextLayerPrimitive>, 2> Layers;
    Ptr<MaskPrimitive> Mask;

    void removeEntryFromLayers(BundleEntry* entry);
};

// src: PC_PDB_2019 0x142479220
void TextPrimitiveBundle::removeEntryFromLayers(BundleEntry* entry) {
    for (size_t index = 0; index < Layers.GetSize(); ++index) {
        Layers[index]->RemoveEntry(entry);
        if (!Layers[index]->MeshCount) {
            Layers.RemoveAt(index);
            --index;
        }
    }
    if (Mask) {
        TextMeshProvider* mesh = entry->pSourceNode->GetMeshProvider();
        if (mesh && mesh->HasMask()) {
            MatrixPoolImpl::HMatrix area;
            FUN_14246c720(mesh, &area);
            Mask->Remove(area);
        }
        if (!Mask->GetAreaCount())
            Mask.Clear();
    }
}
}
}
}   // namespace f4m_142479220
