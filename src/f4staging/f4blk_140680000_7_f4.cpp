// src/f4staging/f4blk_140680000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x140687b90
namespace f4m_140687b90 {
class NiObjectNET : public NiRefObject {
public:
    void RemoveAllControllers();
    void RemoveAllExtraData();
};

class NiUpdateData {
public:
    float time;
    void* camera;
    void* context;
    unsigned int flags;
    NiUpdateData() : time(0.0f), camera(0), context(0), flags(0) {}
};

class BSGeometry;
namespace BSSkin {
class Instance {
public:
    unsigned char pad[0x48];
    BSGeometry* geometry;
};
}

class NiAVObject : public NiObjectNET {
public:
    unsigned char pad10[0x108 - 0x10];
    struct Flags {
        enum { SelectiveUpdate = 2 };
        uint64_t bits;
        void Set(uint64_t mask) { bits |= mask; }
    } flags;
    void Update(NiUpdateData&);
};

class BSGeometry : public NiAVObject {
public:
    unsigned char pad110[0x140 - 0x110];
    BSSkin::Instance* skinInstance;
};

class BSTriShape : public BSGeometry {};
class NiNode : public NiAVObject {};

template<class T> class NiPointer {
    // Q14: pass the pointee by value for the shared release path.
    static void Release(T* object) { if (object) object->DecRefCount(); }
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

namespace BSResource { enum ErrorCode; }
namespace BSModelDB {
struct DBTraits {
    struct ArgsType {
        uint64_t options;
        unsigned char loadFlags : 6;
        ArgsType() : options(0), loadFlags(0x2e) {}
    };
};
BSResource::ErrorCode Demand(const char*, NiPointer<NiNode>&, const DBTraits::ArgsType&);
}

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x140687b90
bool LoadFaceGenGeometry(NiPointer<BSTriShape>& aspReturnMesh, const char* apNIFFilename)
{
    bool success = true;
    NiPointer<NiNode> pn;
    BSModelDB::Demand(apNIFFilename, pn, BSModelDB::DBTraits::ArgsType());
    if (pn) {
        if (aspReturnMesh) {
            aspReturnMesh->RemoveAllControllers();
            aspReturnMesh->RemoveAllExtraData();
            if (aspReturnMesh->skinInstance)
                aspReturnMesh->skinInstance->geometry = aspReturnMesh;
            aspReturnMesh->flags.Set(NiAVObject::Flags::SelectiveUpdate);
        } else {
            success = false;
        }
        NiUpdateData updateData;
        pn->Update(updateData);
    } else {
        success = false;
    }
    return success;
}
}
}   // namespace f4m_140687b90
