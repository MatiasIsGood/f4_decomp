// src/f4staging/f4blk_1422e0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422eaee0
namespace f4m_1422eaee0 {
namespace Scaleform {
namespace GFx {
class State {
public:
    void FUN_14210ec90() const;
};
class Translator : public State {};
class FontLib : public State {};
class FontProvider : public State {};
class FontMap : public State {};

template<class T> class StateRef {
    T* pState;
public:
    explicit StateRef(State* acquired) : pState(static_cast<T*>(acquired)) {}
    ~StateRef()
    {
        if (pState)
            pState->FUN_14210ec90(); // Release the reference acquired by GetStateAddRef.
    }
    T* GetPtr() const { return pState; }
};

class StateBag {
public:
    enum StateType {
        State_Translator = 1,
        State_FontLib = 0x14,
        State_FontProvider = 0x16,
        State_FontMap = 0x17
    };

    virtual ~StateBag();
    virtual StateBag* GetStateBagImpl() const;
    virtual void SetState(StateType type, State* state);
    virtual State* GetStateAddRef(StateType type) const;
};

class FontManagerStates {
public:
    unsigned char CheckStateChange(FontLib*, FontMap*, FontProvider*, Translator*);
};

struct DrawTextManagerImpl {
    unsigned char managerState[0x28];
    FontManagerStates* pFontManagerStates;
};

class DrawTextManagerRefCount {
    unsigned char referenceState[8];
public:
    virtual ~DrawTextManagerRefCount();
};

class DrawTextManager : public DrawTextManagerRefCount, public StateBag {
    DrawTextManagerImpl* pImpl;

protected:
    void CheckFontStatesChange();
};

// src: PC_PDB_2019 0x1422eaee0
void DrawTextManager::CheckFontStatesChange()
{
    const StateRef<Translator> translator(GetStateAddRef(State_Translator));
    const StateRef<FontProvider> provider(GetStateAddRef(State_FontProvider));
    const StateRef<FontMap> map(GetStateAddRef(State_FontMap));
    const StateRef<FontLib> library(GetStateAddRef(State_FontLib));
    pImpl->pFontManagerStates->CheckStateChange(library.GetPtr(), map.GetPtr(), provider.GetPtr(), translator.GetPtr());
}
}
}
}   // namespace f4m_1422eaee0
