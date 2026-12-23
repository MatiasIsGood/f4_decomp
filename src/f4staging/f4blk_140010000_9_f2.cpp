// src/f4staging/f4blk_140010000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1400197e0
namespace f4m_1400197e0 {
class Actor;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(this->data)[i]; }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (&(*this)[index]) T(item);
        return index;
    }

    uint32_t Find(const T& item) const
    {
        uint32_t count = size;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < count && index == 0xffffffff; ++i) {
            if ((*this)[i] == item)
                index = i;
        }
        return index;
    }
};

extern float DAT_145ac7a08;   // the AI clock's current time

class AITimeStamp {
public:
    void SetFromNow(float afDelay) { fTime = DAT_145ac7a08 + afDelay; }

    float fTime;
};

class RangeFollowerInfo {
public:
    AITimeStamp fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};

class RangeLeaderInfo {
public:
    void AddFollower(BSPointerHandle<Actor> ahFollower, BSPointerHandle<Actor> ahLeader, int aiGroup, float afRowSpacing);

private:
    void Regroup(BSPointerHandle<Actor> ahLeader);

    AITimeStamp fExpiration;
    BSTArray<BSPointerHandle<Actor> > FollowersA;
};

class BGSRangeFormationsSingleton {
    friend class RangeLeaderInfo;

private:
    RangeFollowerInfo& GetOrCreateFollowerInfo(BSPointerHandle<Actor> ahFollower);
};

extern BGSRangeFormationsSingleton* DAT_1458ceb20;   // the singleton instance

// src: PC_PDB_2019 0x1400197e0
// Puts a follower in this leader's formation; the formation is rebuilt when the follower is new or its group or row
// spacing changed. Both the follower's and the leader's data are kept alive for two more seconds.
void RangeLeaderInfo::AddFollower(BSPointerHandle<Actor> ahFollower, BSPointerHandle<Actor> ahLeader, int aiGroup, float afRowSpacing)
{
    static const float fLifetime = 2.0f;
    RangeFollowerInfo& rInfo = DAT_1458ceb20->GetOrCreateFollowerInfo(ahFollower);
    rInfo.fExpiration.SetFromNow(fLifetime);
    bool bRegroup = true;
    if (FollowersA.Find(ahFollower) == 0xffffffff)
        FollowersA.Add(ahFollower);
    else if (rInfo.iGroup == aiGroup && rInfo.fRelativeRowSpacing == afRowSpacing)
        bRegroup = false;
    if (bRegroup) {
        rInfo.fRelativeRowSpacing = afRowSpacing;
        rInfo.iGroup = aiGroup;
        Regroup(ahLeader);
    }
    fExpiration.SetFromNow(fLifetime);
}
}   // namespace f4m_1400197e0
