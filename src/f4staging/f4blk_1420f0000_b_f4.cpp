// src/f4staging/f4blk_1420f0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420fbca0
namespace f4m_1420fbca0 {
namespace Scaleform {
struct ArrayDefaultPolicy { size_t Capacity; };
template<class T, int Stat> struct AllocatorGH {};

template<class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    Policy PolicyData;
    void ResizeNoConstruct(const void* heapAddress, size_t count);

    void PushBack(const T& value)
    {
        ResizeNoConstruct(this, Size + 1);
        new (Data + (Size - 1)) T(value);
    }
};

namespace GFx {
class Resource {
public:
    void AddRef();
    void Release();
};
class MovieDefImpl : public Resource {};

template<class T> class ResourcePtr {
    T* pObject;
public:
    ResourcePtr(T* object)
    {
        if (object)
            object->AddRef();
        pObject = object;
    }
    ResourcePtr(const ResourcePtr& other)
    {
        T* object = other.pObject;
        if (object)
            object->AddRef();
        pObject = object;
    }
    ~ResourcePtr()
    {
        if (pObject)
            pObject->Release();
    }
    T* GetPtr() const { return pObject; }
};

class MovieImpl {
public:
    void AddMovieDefToKillList(MovieDefImpl* movieDef);

private:
    struct MDKillListEntry {
        uint64_t CaptureFrameId;
        ResourcePtr<MovieDefImpl> pMovieDef;

        MDKillListEntry(uint64_t frameId, MovieDefImpl* movieDef)
            : CaptureFrameId(frameId), pMovieDef(movieDef) {}
    };
    typedef ArrayDataBase<MDKillListEntry, AllocatorGH<MDKillListEntry, 0x147>, ArrayDefaultPolicy> KillListData;

    unsigned char movieState[0x2fc0];
    KillListData MovieDefKillList;
    unsigned char captureState[0xf0];
    uint64_t CaptureFrameId;
};

// src: PC_PDB_2019 0x1420fbca0
void MovieImpl::AddMovieDefToKillList(MovieDefImpl* movieDef)
{
    if (!movieDef)
        return;

    for (size_t index = 0; index < MovieDefKillList.Size; ++index) {
        if (MovieDefKillList.Data[index].pMovieDef.GetPtr() == movieDef) {
            MovieDefKillList.Data[index].CaptureFrameId = CaptureFrameId;
            return;
        }
    }

    MovieDefKillList.PushBack(MDKillListEntry(CaptureFrameId, movieDef));
}
}
}
}   // namespace f4m_1420fbca0
