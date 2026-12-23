// src/f4staging/f4blk_141870000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14187fb50
namespace f4m_14187fb50 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    const char* m_string;
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
    unsigned char m_padding0C_10[0x10 - 0x0c];
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkbCharacter(hkFinishLoadedObjectFlag flag);
    void setCapabilities(int capabilities);

    hkArray<hkbCharacter*> m_nearbyCharacters;
    unsigned long long m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    void* m_generatorOutput;
    hkStringPtr m_name;
    void* m_ragdollDriver;
    void* m_ragdollInterface;
    void* m_characterControllerDriver;
    void* m_footIkDriver;
    void* m_handIkDriver;
    void* m_dockingDriver;
    void* m_aiControlDriver;
    void* m_setup;
    void* m_behaviorGraph;
    void* m_projectData;
    void* m_animationBindingSet;
    void* m_spatialQueryInterface;
    void* m_world;
    hkArray<void*> m_boneAttachments;
    void* m_eventQueue;
    void* m_characterLuaState;
    void* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};

// src: PC_PDB_2019 0x14187fb50
hkbCharacter::hkbCharacter(hkFinishLoadedObjectFlag flag)
    : m_name(flag)
{
    m_ragdollInterface = nullptr;
    m_aiControlDriver = nullptr;
    m_animationBindingSet = nullptr;
    if (flag.m_finishing)
    {
        if (m_capabilities == -1)
        {
            setCapabilities(0x7f);
        }
        else if (m_effectiveCapabilities == -1)
        {
            setCapabilities(m_capabilities);
        }
    }
}
}   // namespace f4m_14187fb50
