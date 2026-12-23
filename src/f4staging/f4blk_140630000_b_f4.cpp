// src/f4staging/f4blk_140630000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14063bfc0
namespace f4m_14063bfc0 {
struct hknpBodyId
{
    int m_serialAndIndex;
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

class hknpBodyManager
{
public:
    template <class T>
    void setProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue);
};

class hknpWorld
{
public:
    unsigned char pad00[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char pad11[0x67f];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    struct WriteGuard
    {
        hknpThreadSafetyCheck* check;
        WriteGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireWriteAccess(); }
        ~WriteGuard() { check->releaseWriteAccess(); }
    };

    template <class T>
    void setBodyProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue)
    {
        WriteGuard g(&m_threadSafetyCheck);
        m_bodyManager.setProperty<T>(aBodyId, aKey, arValue);
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x20];
    bhkPhysicsSystem* spSystem;

    template <class T>
    bool HasProperty(unsigned short aKey) const;

    hknpBodyId GetBodyId() const;
};

namespace bhkTelekinesisListener
{
    void SubscribeForContacts(bhkNPCollisionObject* apBody);
}

namespace TESHavokUtilities
{
    // src: PC_PDB_2019 0x14063bfc0
    void SetTelekinesisObject(bhkNPCollisionObject* apBody, float afValue)
    {
        if (apBody && !apBody->HasProperty<float>(0xcb2f))
        {
            hknpBodyId bodyId = apBody->GetBodyId();
            if (bodyId.isValid())
                apBody->spSystem->accessWorld()->setBodyProperty<float>(bodyId, 0xcb2f, afValue);
            bhkTelekinesisListener::SubscribeForContacts(apBody);
        }
    }
}
}   // namespace f4m_14063bfc0
