// src/f4staging/f4blk_142b50000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x142b51200
namespace f4m_142b51200 {
// The runtime's locale identifier, whose constructor is imported from the C++ runtime DLL.
namespace std
{
	class locale
	{
	public:
		class __declspec(dllimport) id
		{
		public:
			id(unsigned __int64 value);

			unsigned __int64 identifier;
		};
	};
}

extern std::locale::id DAT_145a73890;
extern std::locale::id DAT_145a73898;

// Dynamic initializers of two std::locale::id statics.
void FUN_142b51200()
{
	::new (static_cast<void*>(&DAT_145a73890)) std::locale::id(0);
}

void FUN_142b51210()
{
	::new (static_cast<void*>(&DAT_145a73898)) std::locale::id(0);
}
}   // namespace f4m_142b51200

// @f4 0x142b51210
namespace f4m_142b51210 {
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

void FUN_142b51210()
{
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142b51210

// @f4 0x142b51dc0
namespace f4m_142b51dc0 {
// src: PC_PDB_2019 0x1429a0d90: bUseNavmeshRaycastRange. One definition, two functions: its dynamic initializer 0x1429a0d90 and its atexit
// destructor 0x142b51dc0.
SettingT<INISettingCollection> bUseNavmeshRaycastRange("bUseNavmeshRaycastRange:Pathfinding", true);
}   // namespace f4m_142b51dc0
