// src/f4staging/f4blk_140670000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14067f540
namespace f4m_14067f540 {
// src: Bethesda's BSFixedString (constructor and destructor are imports)
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

extern uint8_t DAT_145a00ea0[];

void FUN_141b41fc0(void* target, const BSFixedString& value);

// Sets the global string to the empty string.
void FUN_14067f540()
{
    FUN_141b41fc0(DAT_145a00ea0, BSFixedString(NULL));
}
}   // namespace f4m_14067f540

// @f4 0x14067f7b0
namespace f4m_14067f7b0 {
// src: PC_PDB_2019 (Shared/FaceGen/BSFaceGenModel.cpp)
// Types used by BSFaceGenModelExtraData::BSFaceGenModelExtraData, with the layouts the
// 2019-10-20 PC development build reports. None of them is in include/ yet.

class BSFixedString {
public:
    BSFixedString();                                // 0x141b41ca0
    BSFixedString(const char* apsz);                // 0x141b41d40
    BSFixedString(const BSFixedString& rOther);     // 0x141b41d70

    const char* m_psz;                              // +0x0
};

class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long m_uiRefCnt;                       // +0x8
};

class NiExtraData {
public:
    virtual ~NiExtraData();                         // 0x141b96670
    NiExtraData();                                  // 0x141b965e0
    NiExtraData(const BSFixedString& rName);        // 0x141b96610

    BSFixedString m_Name;                           // +0x8
    NiExtraData* m_pNext;                           // +0x10
};

// The intrusive reference count is taken on construction, after the pointer is stored.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject != NULL) {
            _InterlockedIncrement(&m_pObject->m_uiRefCnt);
        }
    }

    T* m_pObject;                                   // +0x0
};

class BSFaceGenModelMeshData : public NiRefObject {};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Ref>
class BSTSmartPointer {
public:
    T* m_pObject;                                   // +0x0
};

struct BSNonReentrantSpinLock {
    volatile long lLocked;                          // +0x0
};

class BSFaceGenModel : public NiRefObject {
public:
    BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount> spMeshData;   // +0x10
    BSNonReentrantSpinLock MeshProtect;                                                     // +0x18
};

class BSFaceGenModelExtraData : public NiExtraData {
public:
    BSFaceGenModelExtraData(BSFaceGenModel* apModel);

    NiPointer<BSFaceGenModel> spModel;              // +0x18
    BSFixedString sBoneNames[128];                  // +0x20
};

extern const BSFixedString DAT_145a00ea0;

// src: PC_PDB_2019 0x14067f7b0
BSFaceGenModelExtraData::BSFaceGenModelExtraData(BSFaceGenModel* apModel) : NiExtraData(DAT_145a00ea0), spModel(apModel)
{
}
}   // namespace f4m_14067f7b0
