#include "f4_common.h"

extern "C" int atexit(void (*)());

class Actor;
class InputEvent;
class ButtonEvent;
class MenuModeChangeEvent;

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(char const* aText) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString const& arOther) throw();
    char const* m_data;                 // +0x00
};

class ValueModifierEffect {
public:
    virtual void vf0();
    virtual void vf1();
protected:
    Actor* GetTarget();
private:
    char pad0[0xa0];   // ValueModifierEffect occupies 0xa8 bytes
};

class BSInputEventReceiver {
public:
    virtual void vf0();
    virtual void vf1();
private:
    char pad0[0x08];
};

class BSInputEventUser {
public:
    virtual void vf0();
    virtual bool ShouldHandleEvent(InputEvent const* apEvent);
    virtual void HandleEvent(ButtonEvent const* apEvent);
};

class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser {
};

template <class T>
class BSTEventSink {
public:
    virtual void vf0();
};

class InputEvent {
public:
    virtual void vf0();
    virtual void vf1();
    virtual BSFixedString const& GetName() const;
};

class JetpackEffect : public ValueModifierEffect,
                      public BSInputEventSingleUser,
                      public BSTEventSink<MenuModeChangeEvent> {
public:
    // inherited virtuals
    virtual bool ShouldHandleEvent(InputEvent const* apEvent);
};

extern "C" Actor* DAT_145aa4388;
extern "C" BSFixedString DAT_145a65840;      // JumpStr
extern "C" unsigned int DAT_145a65848;       // JumpStr init guard
extern "C" char DAT_142cbd274[];             // "Jump"
extern "C" void DAT_142bcaa30();             // JumpStr teardown, registered with atexit

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }

// src: PC_PDB_2019 0x140c608e0
bool JetpackEffect::ShouldHandleEvent(InputEvent const* apEvent)
{
    Actor* pTarget = DAT_145aa4388;
    if (GetTarget() == pTarget)
    {
        if (!(DAT_145a65848 & 1))
        {
            DAT_145a65848 |= 1;
            new (&DAT_145a65840) BSFixedString(DAT_142cbd274);
            atexit(&DAT_142bcaa30);
        }
        if (apEvent->GetName().m_data == DAT_145a65840.m_data)
            return true;
    }
    return false;
}
