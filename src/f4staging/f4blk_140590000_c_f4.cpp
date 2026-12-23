// src/f4staging/f4blk_140590000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14059c2d0
namespace f4m_14059c2d0 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : object(0) {}
    ~SmartPtr_14000ac90() { if (object) object->DecRefCount(); }

    TESObjectREFR* object;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& result);

inline SmartPtr_14000ac90 GetSmartPointer(const ObjectRefHandle& handle)
{
    SmartPtr_14000ac90 result;
    ResolveHandle_14000ac90(&handle.value, result);
    return result;
}

class TESQuest {
public:
    ObjectRefHandle GetAliasedRef(uint32_t aliasID) const;
};

class BGSScene {
public:
    char beforeParentQuest[0xa8];
    TESQuest* parentQuest;
};

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();

protected:
    uint32_t actorAliasID;
    char actionData[0x20 - 0xc];
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

class BGSSceneActionPackage : public BGSSceneAction {
public:
    virtual bool IsPackageActive(BGSScene* scene, TESPackage* package, Actor* actor) const;

private:
    uint32_t currentPackageIndex;
    BSTArray<TESPackage*> packages;
};

// src: PC_PDB_2019 0x14059c2d0
bool BGSSceneActionPackage::IsPackageActive(BGSScene* scene, TESPackage* package, Actor* actor) const
{
    bool active = false;
    if (packages.size && packages[currentPackageIndex] == package) {
        const SmartPtr_14000ac90 reference = GetSmartPointer(scene->parentQuest->GetAliasedRef(actorAliasID));
        if (reference.object == actor)
            active = true;
    }
    return active;
}
}   // namespace f4m_14059c2d0
