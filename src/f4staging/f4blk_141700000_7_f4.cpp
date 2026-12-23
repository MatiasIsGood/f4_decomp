// src/f4staging/f4blk_141700000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"

// @f4 0x141707140
namespace f4m_141707140 {
struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

template <uint32_t SIZE>
class BSStaticStringT {
public:
    BSStaticStringT() : pString(0), sLen(0), sMaxLen(0) {}
    const char* c_str() const { return pString ? pString : ""; }

    char cBuffer[SIZE];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

namespace FilePathUtilities {
    bool Join(const char* apPath, const char* apFile, BSStaticStringT<260>& arResult);
}


class hkbProjectStringData : public hkReferencedObject {
public:
    hkArray<hkStringPtr> m_animationFilenames;
    hkArray<hkStringPtr> m_behaviorFilenames;
    hkArray<hkStringPtr> m_characterFilenames;
    hkArray<hkStringPtr> m_eventNames;
    hkStringPtr m_animationPath;
    hkStringPtr m_behaviorPath;
    hkStringPtr m_characterPath;
};

class hkbProjectData : public hkReferencedObject {
public:
    hkVector4f m_worldUpWS;
    hkRefPtr<hkbProjectStringData> m_stringData;
};

class hkbCharacterData;
extern const hkClass DAT_145b074f0;

class hkbCharacterSetup : public hkReferencedObject {
public:
    hkbCharacterSetup();
    void setData(hkbCharacterData* apData);
    char cPad[0x68 - 0x10];
};

class hkbAssetLoader : public hkReferencedObject {
public:
    virtual void* loadAsset(const char* apRootPath, const char* apFilename, const hkClass& arClass) = 0;
};

class BSResourceAssetLoader : public hkbAssetLoader {
};

struct hkbBehaviorLoadingUtils {
    static void loadRetargetingSkeletonMappers(hkbCharacterSetup* apSetup, hkbAssetLoader& arLoader, const char* apPath, hkArray<hkStringPtr>& arLoadedFiles);
};

void FUN_141707140(const char* apRootPath, hkbProjectData& arhkbProjectData, class hkbCharacter& arhkbCharacter, BSResourceAssetLoader& arResourceAssetLoader);

class hkbCharacter : public hkReferencedObject {
    friend void FUN_141707140(const char* apRootPath, hkbProjectData& arhkbProjectData, hkbCharacter& arhkbCharacter, BSResourceAssetLoader& arResourceAssetLoader);
public:
    char cPad[0x78 - 0x10];
    hkRefPtr<hkbCharacterSetup> m_setup;
private:
    void refreshOutput();
};

// src: PC_PDB_2019 0x141707140 (`anonymous namespace'::LoadCharacterData)
void FUN_141707140(const char* apRootPath, hkbProjectData& arhkbProjectData, hkbCharacter& arhkbCharacter, BSResourceAssetLoader& arResourceAssetLoader)
{
    MemoryContextScope kScope(0x73);
    BSStaticStringT<260> scharacterPath;
    hkbProjectStringData* pStringData = arhkbProjectData.m_stringData;
    FilePathUtilities::Join(apRootPath, pStringData->m_characterPath.cString(), scharacterPath);
    if (pStringData->m_characterFilenames.getSize() >= 1) {
        hkbCharacterData* pData = static_cast<hkbCharacterData*>(arResourceAssetLoader.loadAsset(scharacterPath.c_str(), pStringData->m_characterFilenames[0].cString(), DAT_145b074f0));
        if (pData) {
            hkbCharacterSetup* pSetup = new hkbCharacterSetup();
            pSetup->setData(pData);
            reinterpret_cast<hkReferencedObject*>(pData)->removeReference();
            arhkbCharacter.m_setup = pSetup;
            arhkbCharacter.refreshOutput();
            pSetup->removeReference();

            hkArray<hkStringPtr> loadedFilesA;
            hkbBehaviorLoadingUtils::loadRetargetingSkeletonMappers(arhkbCharacter.m_setup, arResourceAssetLoader, pStringData->m_animationPath.cString(), loadedFilesA);
        }
    }
}
}   // namespace f4m_141707140

// @f4 0x141707610
namespace f4m_141707610 {
class hkClass
{
public:
    const char* getName() const;
};

class hkRootLevelContainer
{
public:
    struct NamedVariant
    {
        hkStringPtr m_name;
        hkStringPtr m_className;
        void* m_object;
    };

    void* findObjectByType(const char* typeName, const void* previousObject) const;

    hkArray<NamedVariant, hkContainerHeapAllocator> m_namedVariants;
};

class hkaSkeleton : public hkReferencedObject
{
};

class hkaSkeletonMapperData
{
public:
    hkRefPtr<const hkaSkeleton> m_skeletonA;
    hkRefPtr<const hkaSkeleton> m_skeletonB;
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    hkaSkeletonMapperData m_mapping;
};

class hknpRagdollData : public hkReferencedObject
{
public:
    unsigned char m_unknown010[0x68];
    hkRefPtr<const hkaSkeleton> m_skeleton;
};

class hkbRagdollInterface : public hkReferencedObject
{
};

class hkbRagdollDriver : public hkReferencedObject
{
public:
    float m_ragdollBlendOutTime;
    unsigned char m_worldFromModelModeData[8];
    hkBool m_autoAddRemoveRagdollToWorld;
    hkBool m_useAsynchronousStepping;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<const hkaSkeletonMapper>, hkContainerHeapAllocator> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUint64 m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    void* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkReferencedObject> m_characterControllerDriver;
    hkRefPtr<hkReferencedObject> m_footIkDriver;
    hkRefPtr<hkReferencedObject> m_handIkDriver;
    hkRefPtr<hkReferencedObject> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;

    void setRagdollInterface(hkbRagdollInterface* ragdollInterface);
};

class hkbnpSerializedRagdollInterface : public hkbRagdollInterface
{
public:
    hkbnpSerializedRagdollInterface(hknpRagdollData* ragdollData);

    hknpRagdollData* m_ragdollData;
};

extern hkClass DAT_145b07570;  // hknpRagdollDataClass
extern hkClass DAT_145b073f0;  // hkaSkeletonMapperClass

// src: PC_PDB_2019 0x141707610
namespace
{
bool LoadRagdoll(hkbCharacter& arhkbCharacter, hkRootLevelContainer const& arRootContainer)
{
    hknpRagdollData* ragdollData =
        static_cast<hknpRagdollData*>(arRootContainer.findObjectByType(DAT_145b07570.getName(), nullptr));
    const hkaSkeleton* ragdollSkeleton = ragdollData ? ragdollData->m_skeleton : nullptr;
    bool loaded = false;
    bool result = ragdollSkeleton != nullptr;
    if (ragdollSkeleton)
    {
        hkbRagdollInterface* ragdollInterface = new hkbnpSerializedRagdollInterface(ragdollData);
        arhkbCharacter.setRagdollInterface(ragdollInterface);
        ragdollInterface->removeReference();

        for (hkaSkeletonMapper* mapper =
                 static_cast<hkaSkeletonMapper*>(arRootContainer.findObjectByType(DAT_145b073f0.getName(), nullptr));
             mapper != nullptr;
             mapper = static_cast<hkaSkeletonMapper*>(
                 arRootContainer.findObjectByType(DAT_145b073f0.getName(), mapper)))
        {
            if (mapper->m_mapping.m_skeletonA == ragdollSkeleton)
                arhkbCharacter.m_setup->m_ragdollToAnimationSkeletonMapper = mapper;
            if (mapper->m_mapping.m_skeletonB == ragdollSkeleton)
                arhkbCharacter.m_setup->m_animationToRagdollSkeletonMapper = mapper;
        }

        if (arhkbCharacter.m_ragdollDriver)
        {
            arhkbCharacter.m_ragdollDriver->m_useAsynchronousStepping = true;
            arhkbCharacter.m_ragdollDriver->m_autoAddRemoveRagdollToWorld = false;
        }
        loaded = true;
    }
    return loaded || result;
}
}  // namespace
}   // namespace f4m_141707610
