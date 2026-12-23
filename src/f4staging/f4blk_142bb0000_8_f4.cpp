// src/f4staging/f4blk_142bb0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bb8120
namespace f4m_142bb8120 {
// Destroys the global ConcreteFormFactory<ActorValueInfo, 98>: clears the factory slot of form type 98 (0x62), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142bb8120 {
public:
    virtual ~FormFactoryBase_142bb8120() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class ActorValueInfo;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142bb8120 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for ActorValueInfo (form type 98).
extern ConcreteFormFactory<ActorValueInfo, 98> DAT_143734878;

// Destroys the global factory at shutdown.
void FUN_142bb8120()
{
    DAT_143734878.ConcreteFormFactory<ActorValueInfo, 98>::~ConcreteFormFactory();
}
}   // namespace f4m_142bb8120

// @f4 0x142bb8290
namespace f4m_142bb8290 {
// src: PC_PDB_2019 0x142a55d80: iEnumRefsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55d80 and its atexit
// destructor 0x142bb8290.
SettingT<INISettingCollection> iEnumRefsAllowedPerFrame("iEnumRefsAllowedPerFrame:General", 1);
}   // namespace f4m_142bb8290

// @f4 0x142bb82d0
namespace f4m_142bb82d0 {
// src: PC_PDB_2019 0x142a55de0: iMaxPathRequestsPerFrameTracked. One definition, two functions: its dynamic initializer 0x142a55de0 and its atexit
// destructor 0x142bb82d0.
SettingT<INISettingCollection> iMaxPathRequestsPerFrameTracked("iMaxPathRequestsPerFrameTracked:Pathfinding", 32);
}   // namespace f4m_142bb82d0

// @f4 0x142bb8310
namespace f4m_142bb8310 {
// src: PC_PDB_2019 0x142a55e40: iPathRequestsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55e40 and its atexit
// destructor 0x142bb8310.
SettingT<INISettingCollection> iPathRequestsAllowedPerFrame("iPathRequestsAllowedPerFrame:Pathfinding", 2);
}   // namespace f4m_142bb8310

// @f4 0x142bb8350
namespace f4m_142bb8350 {
// src: PC_PDB_2019 0x142a55ea0: iUpdateDetectionsAllowedPerFrame. One definition, two functions: its dynamic initializer 0x142a55ea0 and its atexit
// destructor 0x142bb8350.
SettingT<INISettingCollection> iUpdateDetectionsAllowedPerFrame("iUpdateDetectionsAllowedPerFrame:General", 100);
}   // namespace f4m_142bb8350
