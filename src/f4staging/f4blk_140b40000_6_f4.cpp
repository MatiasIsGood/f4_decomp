// src/f4staging/f4blk_140b40000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b46e20
namespace f4m_140b46e20 {
// src: PC_PDB_2019 0x140b46e20

// The engine's per-thread allocation tag, at offset 0x9c0 of the thread-local block.
// src: reasoned name
extern "C" __declspec(thread) int DAT_146a8c9c0;

namespace Scaleform
{
namespace GFx
{

// One ActionScript value. Only the layout and the members this unit touches are declared.
// src: PC_PDB_2019 (Scaleform::GFx::Value)
class Value
{
public:
	// The interface a value hands member calls to.
	// src: PC_PDB_2019 (Scaleform::GFx::Value::ObjectInterface)
	class ObjectInterface
	{
	public:
		bool Invoke(void* pthis, Value* pRetVal, const char* pMethodName,
			const Value* pArgs, unsigned __int64 nArgs, bool bDisplayObject);
		void ObjectRelease(Value* pValue, void* pData);
	};

	enum ValueType
	{
		VT_Undefined     = 0,
		VT_Null          = 1,
		VT_Boolean       = 2,
		VT_Int           = 3,
		VT_UInt          = 4,
		VT_Number        = 5,
		VT_String        = 6,
		VT_StringW       = 7,
		VT_Object        = 8,
		VT_Array         = 9,
		VT_DisplayObject = 10
	};

	Value(double anNumber) : pInterface(0), Type(VT_Number), NValue(anNumber) {}

	~Value()
	{
		if ((unsigned char)(Type >> 6) & 1)
		{
			pInterface->ObjectRelease(this, pData);
			pInterface = 0;
		}
		Type = 0;
	}

	bool Invoke(const char* pMethodName, Value* pArgs, unsigned __int64 nArgs,
		Value* pRetVal = 0)
	{
		return pInterface->Invoke(pData, pRetVal, pMethodName, pArgs, nArgs,
			(Type & 0x8F) == (unsigned)VT_DisplayObject);
	}

	ObjectInterface* pInterface;   // +0x00
	unsigned int Type;             // +0x08
	unsigned int unk00C;           // +0x0c
	union
	{
		double NValue;             // +0x10
		void* pData;
		const char* pString;
	};
	void* pExtra;                  // +0x18
};

} // namespace GFx
} // namespace Scaleform

// Marks the thread's allocation tag for the lifetime of the object.
// src: reasoned name
class AllocTagScope
{
public:
	explicit AllocTagScope(int aTag) : m_oldTag(DAT_146a8c9c0) { DAT_146a8c9c0 = aTag; }
	~AllocTagScope() { DAT_146a8c9c0 = m_oldTag; }

private:
	int m_oldTag;
};

// src: PC_PDB_2019 0x140b46e20
class CreationClubMenu
{
public:
	char pad000[0x20];

	Scaleform::GFx::Value menuObj;   // +0x20

protected:
	void OnRightStickInput(float afXDelta, float afYDelta);
};

// src: PC_PDB_2019 0x140b46e20
void CreationClubMenu::OnRightStickInput(float afXDelta, float afYDelta)
{
	AllocTagScope tag(0x42);

	Scaleform::GFx::Value params[2] = { afXDelta, afYDelta };
	menuObj.Invoke("OnRightStickInput", params, 2);
}
}   // namespace f4m_140b46e20
