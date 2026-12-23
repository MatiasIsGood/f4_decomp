// src/f4staging/f4blk_140b90000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140b969b0
namespace f4m_140b969b0 {
class TESForm {
public:
    virtual ~TESForm();

private:
    char formFields[0x18];
};

class TESGlobal : public TESForm {
public:
    char globalData[0x10];
    float value;
};

class BGSListForm : public TESForm {
public:
    int GetItemIndex(const TESForm* form) const;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    NiPointer(NiPointer&& other) : object(other.object) { other.object = nullptr; }

    NiPointer& operator=(NiPointer&& other)
    {
        if (this != &other) {
            if (object)
                object->DecRefCount();
            object = other.object;
            other.object = nullptr;
        }
        return *this;
    }

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    NiPointer<T> get() const;
};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

template <class T, class Handle>
NiPointer<T> BSPointerHandle<T, Handle>::get() const
{
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, result);
    return result;
}

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class PipboyMapData {
public:
    ObjectRefHandle GetTravelLocationRefr(unsigned int locationIndex) const;
};

class PipboyDataManager {
    char dataGroups[0x7f0];

public:
    PipboyMapData mapData;
};

enum DifficultyLevel { kSurvival = 6 };

class Actor : public TESObjectREFR {
public:
    bool IsOnMount() const;
};

class PlayerCharacter : public Actor {
public:
    DifficultyLevel GetDifficultyLevel() const;
};

extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" TESGlobal* DAT_1459dc910;
extern "C" BGSListForm* DAT_1459dc8d8;
extern "C" const PipboyDataManager* DAT_1458d0af0;

namespace nsPipboyMenu {

// src: PC_PDB_2019 0x140b969b0
bool CheckHardcoreFastTravel(unsigned int locationIndex)
{
    bool allowFastTravel = true;
    if (DAT_145aa4388->GetDifficultyLevel() == kSurvival && locationIndex != UINT32_MAX) {
        const TESGlobal* restriction = DAT_1459dc910;
        const BGSListForm* travelLocations = DAT_1459dc8d8;
        bool allowedLocation = false;
        if (restriction)
            allowedLocation = 0.0f == restriction->value;
        if (!allowedLocation && travelLocations) {
            NiPointer<TESObjectREFR> location;
            location = DAT_1458d0af0->mapData.GetTravelLocationRefr(locationIndex).get();
            allowedLocation = travelLocations->GetItemIndex(location.get()) >= 0;
        }
        if (!DAT_145aa4388->IsOnMount() && !allowedLocation)
            allowFastTravel = false;
    }
    return allowFastTravel;
}

} // namespace nsPipboyMenu
}   // namespace f4m_140b969b0
