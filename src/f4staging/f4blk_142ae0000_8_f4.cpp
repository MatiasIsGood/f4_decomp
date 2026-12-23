// src/f4staging/f4blk_142ae0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142ae86b0
namespace f4m_142ae86b0 {
// Havok's run-time type record: name, scoped name, the finish and clean-up routines for loaded objects, the vtable
// and the object size.
struct hkTypeInfo
{
	const char* m_typeName;
	const char* m_scopedName;
	void (*m_finishLoadedObject)(void* a_object, int a_finishing);
	void (*m_cleanupLoadedObject)(void* a_object);
	const void* m_vtable;
	uint64_t m_size;

	hkTypeInfo(const char* a_typeName, const char* a_scopedName, void (*a_finish)(void*, int), void (*a_cleanup)(void*), const void* a_vtable, uint64_t a_size) :
		m_typeName(a_typeName), m_scopedName(a_scopedName), m_finishLoadedObject(a_finish), m_cleanupLoadedObject(a_cleanup), m_vtable(a_vtable), m_size(a_size)
	{
	}
};

extern hkTypeInfo DAT_145b0b250;

const void* FUN_141a789c0();
void FUN_141a78980(void* a_object, int a_finishing);
void FUN_141a789b0(void* a_object);

// Dynamic initialiser of hkbBindable's type record (the global hkbBindableTypeInfo; src: the strings it stores).
void FUN_142ae86b0()
{
	new (&DAT_145b0b250) hkTypeInfo("hkbBindable", "!hkbBindable", FUN_141a78980, FUN_141a789b0, FUN_141a789c0(), 0x30);
}
}   // namespace f4m_142ae86b0
