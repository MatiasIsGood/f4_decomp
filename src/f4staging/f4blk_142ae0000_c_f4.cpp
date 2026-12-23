// src/f4staging/f4blk_142ae0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142aecaa0
namespace f4m_142aecaa0 {
// src: PC_PDB_2019 0x142aecaa0: iKeepAliveSendDelayMs. One definition, two functions: its dynamic initializer 0x142aecaa0 and its atexit
// destructor 0x142bfd1d0.
SettingT<INISettingCollection> iKeepAliveSendDelayMs("iKeepAliveSendDelayMs:Companion", 1000);
}   // namespace f4m_142aecaa0

// @f4 0x142aecb00
namespace f4m_142aecb00 {
// src: PC_PDB_2019 0x142aecb00: iMaxIncomingMessageSize. One definition, two functions: its dynamic initializer 0x142aecb00 and its atexit
// destructor 0x142bfd210.
SettingT<INISettingCollection> iMaxIncomingMessageSize("iMaxIncomingMessageSize:Companion", 1000000);
}   // namespace f4m_142aecb00

// @f4 0x142aecb60
namespace f4m_142aecb60 {
// src: PC_PDB_2019 0x142aecb60: iReceiveBufferInitialSize. One definition, two functions: its dynamic initializer 0x142aecb60 and its atexit
// destructor 0x142bfd250.
SettingT<INISettingCollection> iReceiveBufferInitialSize("iReceiveBufferInitialSize:Companion", 256);
}   // namespace f4m_142aecb60

// @f4 0x142aecbc0
namespace f4m_142aecbc0 {
// src: PC_PDB_2019 0x142aecbc0: iSmartglassReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecbc0 and its atexit
// destructor 0x142bfd290.
SettingT<INISettingCollection> iSmartglassReceiveTimeoutMs("iSmartglassReceiveTimeoutMs:Companion", 2000);
}   // namespace f4m_142aecbc0

// @f4 0x142aecc20
namespace f4m_142aecc20 {
// src: PC_PDB_2019 0x142aecc20: iSocketAcceptTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecc20 and its atexit
// destructor 0x142bfd2d0.
SettingT<INISettingCollection> iSocketAcceptTimeoutMs("iSocketAcceptTimeoutMs:Companion", 800);
}   // namespace f4m_142aecc20

// @f4 0x142aecc80
namespace f4m_142aecc80 {
// src: PC_PDB_2019 0x142aecc80: iSocketReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecc80 and its atexit
// destructor 0x142bfd310.
SettingT<INISettingCollection> iSocketReceiveTimeoutMs("iSocketReceiveTimeoutMs:Companion", 2000);
}   // namespace f4m_142aecc80

// @f4 0x142aecce0
namespace f4m_142aecce0 {
// src: PC_PDB_2019 0x142aecce0: iSocketSendTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecce0 and its atexit
// destructor 0x142bfd350.
SettingT<INISettingCollection> iSocketSendTimeoutMs("iSocketSendTimeoutMs:Companion", 5000);
}   // namespace f4m_142aecce0

// @f4 0x142aece60
namespace f4m_142aece60 {
// The imported constructor of std::locale::id (msvcp110), declared out of line so the call goes through the import.
namespace std
{
    class locale
    {
    public:
        class id
        {
        public:
            __declspec(dllimport) id(unsigned __int64 aVal = 0);
            unsigned __int64 _Id;
        };
    };
}

// Dynamic initializer of a std::locale::id object (a facet's static id), constructed with value 0.
// Which facet's id it is cannot be read from the code. Name unknown.
extern std::locale::id DAT_145a73890;

void FUN_142aece60()
{
    new (&DAT_145a73890) std::locale::id(0);
}
}   // namespace f4m_142aece60

// @f4 0x142aece70
namespace f4m_142aece70 {
// The imported constructor of std::locale::id (msvcp110), declared out of line so the call goes through the import.
namespace std
{
    class locale
    {
    public:
        class id
        {
        public:
            __declspec(dllimport) id(unsigned __int64 aVal = 0);
            unsigned __int64 _Id;
        };
    };
}

// Dynamic initializer of a std::locale::id object (a facet's static id), constructed with value 0.
// Which facet's id it is cannot be read from the code. Name unknown.
extern std::locale::id DAT_145a73898;

void FUN_142aece70()
{
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142aece70
