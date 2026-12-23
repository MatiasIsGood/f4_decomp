// src/f4staging/f4blk_1421e0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1421ecf10
namespace f4m_1421ecf10 {
namespace Scaleform {
namespace GFx {

class Resource {
public:
    void AddRef();
    void Release();
};

class ResourceBinding;

struct ResourceBindData {
    ResourceBindData() : resource(nullptr), binding(nullptr) {}
    ResourceBindData(const ResourceBindData& other) : resource(nullptr) { *this = other; }
    ~ResourceBindData()
    {
        if (resource)
            resource->Release();
    }

    ResourceBindData& operator=(const ResourceBindData& other)
    {
        if (other.resource)
            other.resource->AddRef();
        if (resource)
            resource->Release();
        resource = other.resource;
        binding = other.binding;
        return *this;
    }

    Resource* resource;
    ResourceBinding* binding;
};

class ResourceBinding {
public:
    void GetResourceData_Locked(ResourceBindData* result, unsigned int index) const;

private:
    class LockGuard {
    public:
        explicit LockGuard(CRITICAL_SECTION& section) : lock(section) { EnterCriticalSection(&lock); }
        ~LockGuard() { LeaveCriticalSection(&lock); }

    private:
        CRITICAL_SECTION& lock;
    };

    void* owner;
    volatile unsigned int resourceCount;
    const ResourceBindData* volatile data;
    mutable CRITICAL_SECTION lock;
};

// src: PC_PDB_2019 0x1421ecf10
void ResourceBinding::GetResourceData_Locked(ResourceBindData* result, unsigned int index) const
{
    LockGuard guard(lock);
    *result = index < resourceCount ? data[index] : ResourceBindData();
}

}
}
}   // namespace f4m_1421ecf10
