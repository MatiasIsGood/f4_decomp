// src/f4staging/f4blk_1427d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x1427d7170
namespace f4m_1427d7170 {
class NiAVObject : public NiRefObject {};

class BSInstanceGroup : public NiAVObject {
public:
    void RemoveAll();
};

class BSPortalGraph {
public:
    void DetachAlwaysRenderChild(NiAVObject* object);
};

struct InstanceMapContext {
    char unknown[0x238];
    BSPortalGraph* portalGraph;
};

template<class T> class NiPointer {
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) { if (ptr) ptr->IncRefCount(); }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    T* get() const { return ptr; }
private:
    T* ptr;
};

typedef NiPointer<BSInstanceGroup> InstanceGroupPtr;
struct InstanceGroups : BSTArrayHeapAllocator, BSTArrayBase {
    InstanceGroupPtr* items() { return static_cast<InstanceGroupPtr*>(data); }
    void clear() {
        InstanceGroupPtr* item = items();
        if (item) {
            if (size) {
                size_t left = size;
                do {
                    item->~InstanceGroupPtr();
                    ++item;
                } while (--left);
            }
            Deallocate();
            size = 0;
        }
    }
};

extern InstanceGroups DAT_146721b40;
extern InstanceMapContext* DAT_146721b70;
extern bool DAT_1467220d8;

class BSShaderManager {
public:
    static bool StartMapForInstancing();
};

// src: PC_PDB_2019 0x1427d7170
bool BSShaderManager::StartMapForInstancing()
{
    if (DAT_1467220d8) {
        for (unsigned int i = 0; i < DAT_146721b40.size; ++i) {
            InstanceGroupPtr group = DAT_146721b40.items()[i];
            if (group.get()) {
                group.get()->RemoveAll();
                DAT_146721b70->portalGraph->DetachAlwaysRenderChild(group.get());
            }
        }
        DAT_146721b40.clear();
        DAT_1467220d8 = false;
        return false;
    }
    DAT_1467220d8 = true;
    return true;
}
}   // namespace f4m_1427d7170
