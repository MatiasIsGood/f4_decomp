// src/f4staging/f4blk_1412f0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>

// @f4 0x1412ff870
namespace f4m_1412ff870 {
class TESObjectREFRDef {
public:
    class IAliasFunctor {
    public:
        __forceinline virtual ~IAliasFunctor() {}
        virtual bool operator()(void* alias) = 0;
    };
};

namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList;
}

template <class List>
class DispatchAndClean : public TESObjectREFRDef::IAliasFunctor {
public:
    __forceinline virtual ~DispatchAndClean() {}
    virtual bool operator()(void* alias) { return callback(), true; }

    uint64_t unk08;
    uint64_t unk10;
    std::function<void()> callback;
};
}

typedef GameScript::DispatchAndClean<GameScript::Internal::RadiationDamageRegistrationList> RadiationDispatch;

// Destroys the dispatcher (non-deleting).
void FUN_1412ff870(RadiationDispatch* dispatch) {
    dispatch->RadiationDispatch::~RadiationDispatch();
}
}   // namespace f4m_1412ff870
