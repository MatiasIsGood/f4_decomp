// src/f4staging/f4blk_142b60000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b6d010
namespace f4m_142b6d010 {
// Destroys the global ConcreteFormFactory<BGSAction, 6>: clears the factory slot of form type 6 (0x6), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d010 {
public:
    virtual ~FormFactoryBase_142b6d010() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSAction;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d010 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSAction (form type 6).
extern ConcreteFormFactory<BGSAction, 6> DAT_143711708;

// Destroys the global factory at shutdown.
void FUN_142b6d010()
{
    DAT_143711708.ConcreteFormFactory<BGSAction, 6>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d010

// @f4 0x142b6d040
namespace f4m_142b6d040 {
// Destroys the global ConcreteFormFactory<BGSAssociationType, 127>: clears the factory slot of form type 127 (0x7f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d040 {
public:
    virtual ~FormFactoryBase_142b6d040() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSAssociationType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d040 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSAssociationType (form type 127).
extern ConcreteFormFactory<BGSAssociationType, 127> DAT_1437117d0;

// Destroys the global factory at shutdown.
void FUN_142b6d040()
{
    DAT_1437117d0.ConcreteFormFactory<BGSAssociationType, 127>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d040

// @f4 0x142b6d140
namespace f4m_142b6d140 {
// Destroys the global ConcreteFormFactory<BGSBodyPartData, 96>: clears the factory slot of form type 96 (0x60), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d140 {
public:
    virtual ~FormFactoryBase_142b6d140() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSBodyPartData;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d140 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSBodyPartData (form type 96).
extern ConcreteFormFactory<BGSBodyPartData, 96> DAT_1437119f8;

// Destroys the global factory at shutdown.
void FUN_142b6d140()
{
    DAT_1437119f8.ConcreteFormFactory<BGSBodyPartData, 96>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d140

// @f4 0x142b6d180
namespace f4m_142b6d180 {
// Destroys the global ConcreteFormFactory<BGSDialogueBranch, 119>: clears the factory slot of form type 119 (0x77), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d180 {
public:
    virtual ~FormFactoryBase_142b6d180() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSDialogueBranch;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d180 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSDialogueBranch (form type 119).
extern ConcreteFormFactory<BGSDialogueBranch, 119> DAT_143711ad8;

// Destroys the global factory at shutdown.
void FUN_142b6d180()
{
    DAT_143711ad8.ConcreteFormFactory<BGSDialogueBranch, 119>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d180

// @f4 0x142b6d2e0
namespace f4m_142b6d2e0 {
// Destroys the global ConcreteFormFactory<BGSEquipSlot, 124>: clears the factory slot of form type 124 (0x7c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d2e0 {
public:
    virtual ~FormFactoryBase_142b6d2e0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSEquipSlot;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d2e0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSEquipSlot (form type 124).
extern ConcreteFormFactory<BGSEquipSlot, 124> DAT_143713820;

// Destroys the global factory at shutdown.
void FUN_142b6d2e0()
{
    DAT_143713820.ConcreteFormFactory<BGSEquipSlot, 124>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d2e0

// @f4 0x142b6d340
namespace f4m_142b6d340 {
// Destroys the global ConcreteFormFactory<BGSHeadPart, 15>: clears the factory slot of form type 15 (0xf), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d340 {
public:
    virtual ~FormFactoryBase_142b6d340() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSHeadPart;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d340 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSHeadPart (form type 15).
extern ConcreteFormFactory<BGSHeadPart, 15> DAT_143713930;

// Destroys the global factory at shutdown.
void FUN_142b6d340()
{
    DAT_143713930.ConcreteFormFactory<BGSHeadPart, 15>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d340

// @f4 0x142b6d370
namespace f4m_142b6d370 {
// Destroys the global ConcreteFormFactory<BGSIdleMarker, 49>: clears the factory slot of form type 49 (0x31), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d370 {
public:
    virtual ~FormFactoryBase_142b6d370() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSIdleMarker;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d370 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSIdleMarker (form type 49).
extern ConcreteFormFactory<BGSIdleMarker, 49> DAT_143713a80;

// Destroys the global factory at shutdown.
void FUN_142b6d370()
{
    DAT_143713a80.ConcreteFormFactory<BGSIdleMarker, 49>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d370

// @f4 0x142b6d420
namespace f4m_142b6d420 {
// Destroys the global ConcreteFormFactory<BGSKeyword, 4>: clears the factory slot of form type 4 (0x4), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d420 {
public:
    virtual ~FormFactoryBase_142b6d420() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSKeyword;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d420 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSKeyword (form type 4).
extern ConcreteFormFactory<BGSKeyword, 4> DAT_143713b58;

// Destroys the global factory at shutdown.
void FUN_142b6d420()
{
    DAT_143713b58.ConcreteFormFactory<BGSKeyword, 4>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d420

// @f4 0x142b6d480
namespace f4m_142b6d480 {
// Destroys the global ConcreteFormFactory<BGSMovementType, 131>: clears the factory slot of form type 131 (0x83), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d480 {
public:
    virtual ~FormFactoryBase_142b6d480() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSMovementType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d480 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSMovementType (form type 131).
extern ConcreteFormFactory<BGSMovementType, 131> DAT_143713ce8;

// Destroys the global factory at shutdown.
void FUN_142b6d480()
{
    DAT_143713ce8.ConcreteFormFactory<BGSMovementType, 131>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d480

// @f4 0x142b6d560
namespace f4m_142b6d560 {
// Destroys the global ConcreteFormFactory<BGSNote, 50>: clears the factory slot of form type 50 (0x32), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d560 {
public:
    virtual ~FormFactoryBase_142b6d560() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSNote;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d560 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSNote (form type 50).
extern ConcreteFormFactory<BGSNote, 50> DAT_143713e18;

// Destroys the global factory at shutdown.
void FUN_142b6d560()
{
    DAT_143713e18.ConcreteFormFactory<BGSNote, 50>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d560

// @f4 0x142b6d720
namespace f4m_142b6d720 {
// Destroys the global ConcreteFormFactory<BGSPerk, 95>: clears the factory slot of form type 95 (0x5f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d720 {
public:
    virtual ~FormFactoryBase_142b6d720() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSPerk;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d720 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSPerk (form type 95).
extern ConcreteFormFactory<BGSPerk, 95> DAT_143713f00;

// Destroys the global factory at shutdown.
void FUN_142b6d720()
{
    DAT_143713f00.ConcreteFormFactory<BGSPerk, 95>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d720

// @f4 0x142b6da20
namespace f4m_142b6da20 {
// src: PC_PDB_2019 0x1429d45e0: uQuestTargetRepathInterval. One definition, two functions: its dynamic initializer 0x1429d45e0 and its atexit
// destructor 0x142b6da20.
SettingT<GameSettingCollection> uQuestTargetRepathInterval("uQuestTargetRepathInterval", 5u);
}   // namespace f4m_142b6da20

// @f4 0x142b6dc90
namespace f4m_142b6dc90 {
// Destroys the global ConcreteFormFactory<BGSRelationship, 125>: clears the factory slot of form type 125 (0x7d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6dc90 {
public:
    virtual ~FormFactoryBase_142b6dc90() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSRelationship;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6dc90 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSRelationship (form type 125).
extern ConcreteFormFactory<BGSRelationship, 125> DAT_143714520;

// Destroys the global factory at shutdown.
void FUN_142b6dc90()
{
    DAT_143714520.ConcreteFormFactory<BGSRelationship, 125>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6dc90

// @f4 0x142b6dde0
namespace f4m_142b6dde0 {
// Destroys the global ConcreteFormFactory<BGSScene, 126>: clears the factory slot of form type 126 (0x7e), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6dde0 {
public:
    virtual ~FormFactoryBase_142b6dde0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSScene;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6dde0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSScene (form type 126).
extern ConcreteFormFactory<BGSScene, 126> DAT_143714788;

// Destroys the global factory at shutdown.
void FUN_142b6dde0()
{
    DAT_143714788.ConcreteFormFactory<BGSScene, 126>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6dde0
