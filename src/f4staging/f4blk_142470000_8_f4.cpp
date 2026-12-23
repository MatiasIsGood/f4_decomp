// src/f4staging/f4blk_142470000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142478630
namespace f4m_142478630 {
namespace Scaleform {

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void Release();

    uint32_t refCount;
    uint32_t padding;
};

template <class T>
class Ptr
{
public:
    T* pObject;

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    Ptr<T>& operator=(T* p)
    {
        if (pObject != 0)
            pObject->Release();
        pObject = p;
        return *this;
    }
};

namespace Render {

namespace MatrixPoolImpl {
struct DataHeader
{
    void Release();
};

struct EntryHandle
{
    DataHeader* pHeader;
};
} // namespace MatrixPoolImpl

} // namespace Render
} // namespace Scaleform

extern Scaleform::Render::MatrixPoolImpl::EntryHandle DAT_143873020;

namespace Scaleform {
namespace Render {

class HMatrix
{
public:
    MatrixPoolImpl::EntryHandle* pHandle;

    ~HMatrix()
    {
        if (pHandle != &DAT_143873020)
            pHandle->pHeader->Release();
    }

    bool operator==(const HMatrix& other) const { return pHandle == other.pHandle; }
};

class TreeCacheText;
class BundleEntry;

class TextMeshProvider
{
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint32_t Flags;
    uint32_t field24;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    void* pMesh;
    void* pMeshData;

    bool HasMask() const { return ((static_cast<uint8_t>(Flags >> 8)) & 1) != 0; }
    HMatrix FUN_14246c720();
};

class BundleEntry
{
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    TreeCacheText* pSourceNode;
};

class TreeCacheText
{
public:
    TextMeshProvider* GetMeshProvider();

    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    BundleEntry SorterShapeNode;
};

class TextPrimitiveBundleEntry
{
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    TreeCacheText* pSourceNode;
};

struct TextLayerPrimitive
{
    bool RemoveEntry(BundleEntry* pentry);

    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint32_t EntryCount;
};

template <class T, int N>
class ArrayReserveLH_Mov
{
public:
    unsigned __int64 Size;
    union
    {
        T* pData;
        uint64_t StaticBuf[N];
    };

    T* GetData()
    {
        return (Size > N) ? pData : reinterpret_cast<T*>(StaticBuf);
    }

    T& operator[](unsigned __int64 index)
    {
        return GetData()[index];
    }

    unsigned __int64 GetSize() const { return Size; }
    void RemoveAt(unsigned __int64 index);
};

class MaskPrimitive : public RefCountVImpl
{
public:
    uint64_t field10;
    MatrixPoolImpl::EntryHandle** ppData;
    unsigned __int64 MaskCount;

    unsigned __int64 GetMaskCount() const { return MaskCount; }
    void Remove(unsigned __int64 index, unsigned __int64 count);
};

class RenderQueueItem
{
public:
    class Interface
    {
    public:
        virtual ~Interface() {}
    };
};

class Bundle
{
public:
    virtual ~Bundle() {}
    virtual void RemoveEntries(unsigned __int64 index, unsigned __int64 count);

    uint64_t field08;
    TextPrimitiveBundleEntry** ppEntries;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
};

class TextPrimitiveBundle : public Bundle, public RenderQueueItem::Interface
{
public:
    ArrayReserveLH_Mov<Ptr<TextLayerPrimitive>, 2> Layers;
    Ptr<MaskPrimitive> pMaskPrimitive;

    virtual void RemoveEntries(unsigned __int64 index, unsigned __int64 count);
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x142478630
void Scaleform::Render::TextPrimitiveBundle::RemoveEntries(unsigned __int64 index, unsigned __int64 count)
{
    for (unsigned __int64 i = index; i < index + count; ++i)
    {
        TreeCacheText* ptext = ppEntries[i]->pSourceNode;
        TextMeshProvider* pmp = ptext->GetMeshProvider();
        if (pmp != 0 && pmp->pMesh != 0)
        {
            BundleEntry* pentry = &ptext->SorterShapeNode;
            for (unsigned __int64 j = 0; j < Layers.GetSize(); ++j)
            {
                Layers[j]->RemoveEntry(pentry);
                if (Layers[j]->EntryCount == 0)
                {
                    Layers.RemoveAt(j);
                    --j;
                }
            }

            if (pMaskPrimitive != 0)
            {
                TextMeshProvider* pmaskMp = pentry->pSourceNode->GetMeshProvider();
                if (pmaskMp != 0 && pmaskMp->HasMask())
                {
                    HMatrix maskMat = pmaskMp->FUN_14246c720();
                    MaskPrimitive* pmask = pMaskPrimitive;
                    unsigned __int64 maskCount = pmask->GetMaskCount();
                    MatrixPoolImpl::EntryHandle** pdata = pmask->ppData;
                    for (unsigned __int64 k = 0; k < maskCount; ++k)
                    {
                        if (pdata[k] == maskMat.pHandle)
                        {
                            pmask->Remove(k, 1);
                            break;
                        }
                    }
                }

                if (pMaskPrimitive->GetMaskCount() == 0)
                {
                    pMaskPrimitive = 0;
                }
            }

            pmp->pMesh = 0;
            pmp->pMeshData = 0;
        }
    }

    Bundle::RemoveEntries(index, count);
}
}   // namespace f4m_142478630
