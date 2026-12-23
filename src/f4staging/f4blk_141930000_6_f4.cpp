// src/f4staging/f4blk_141930000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419366d0
namespace f4m_1419366d0 {
// Havok 2014.1 hkTypeManager.h, only what this function uses.
class hkTypeManager : public hkReferencedObject
{
	public:
		enum SubType
		{
			SUB_TYPE_INVALID,
			SUB_TYPE_VOID,
			SUB_TYPE_BYTE,
			SUB_TYPE_REAL,
			SUB_TYPE_INT,
			SUB_TYPE_CSTRING,
			SUB_TYPE_CLASS,
			SUB_TYPE_POINTER,
			SUB_TYPE_ARRAY,
			SUB_TYPE_TUPLE,
			SUB_TYPE_COUNT_OF
		};

		struct Type
		{
			__forceinline hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
			__forceinline SubType getSubType() const { return m_subType; }

			static void __cdecl getTypePath(Type* type, hkArray<Type*>& types);

			protected:
			SubType m_subType;
			Type* m_parent;
			union
			{
				const char* m_name;
				int m_size;
			} m_extra;
		};

		Type* addClass(const char* clsName);
		hkBool isOwned(Type* type) const;
		Type* copyType(Type* type);
		Type* getSubType(SubType type) const { return m_builtInTypes[type]; }
		Type* replaceParent(Type* typeIn, Type* parent);

	public:
		Type* m_homogenousClass;
		Type* m_builtInTypes[SUB_TYPE_COUNT_OF];
};

// hkTypeManager::Type::getTypeName (name missing from the shared map)
extern "C" const char* FUN_141935b80(const hkTypeManager::Type* type);

// src: PC_PDB_2019 0x1419366d0
hkTypeManager::Type* hkTypeManager::copyType(Type* type)
{
	if ( isOwned(type) )
	{
		return type;
	}

	hkInplaceArray<Type*, 16> path;
	Type::getTypePath(type, path);

	Type* last = path.back();
	Type* newType;
	if ( last->getSubType() == SUB_TYPE_CLASS )
	{
		newType = addClass(FUN_141935b80(last));
	}
	else
	{
		newType = getSubType(last->getSubType());
	}

	if ( !newType )
	{
		return 0;
	}
	for ( int i = path.getSize() - 2; i >= 0; i-- )
	{
		newType = replaceParent(path[i], newType);
	}
	return newType;
}
}   // namespace f4m_1419366d0

// @f4 0x141936a30
namespace f4m_141936a30 {
// hkTypeManager::replaceTerminal
// src: PC_PDB_2019 0x141936a30

class hkTypeManager {
public:
    struct Type {
        int m_subType;   // 00
        Type* m_parent;  // 08
    };

    Type* replaceParent(Type* type, Type* newParent);
    Type* replaceTerminal(Type* type, Type* newTerminal);
};

hkTypeManager::Type* hkTypeManager::replaceTerminal(Type* type, Type* newTerminal)
{
    hkInplaceArray<Type*, 16> path;
    Type* cur = type;
    do {
        path.pushBack(cur);
        cur = cur->m_parent;
    } while (cur != 0);
    if (path[path.getSize() - 1] == newTerminal) {
        return type;
    }
    Type* result = newTerminal;
    for (int i = path.getSize() - 1; i >= 0; --i) {
        result = replaceParent(path[i], result);
    }
    return result;
}
}   // namespace f4m_141936a30
