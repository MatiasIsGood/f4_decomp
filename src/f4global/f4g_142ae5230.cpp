#include "f4_common.h"

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

// src: Havok 2014.1.0 SDK
class hkTypeInfo
{
public:
    typedef void (*FinishLoadedObjectFunction)(void*, int);
    typedef void (*CleanupLoadedObjectFunction)(void*);

    hkTypeInfo(const char* name, const char* scopedName, FinishLoadedObjectFunction finish,
               CleanupLoadedObjectFunction cleanup, const void* vtable, size_t size)
        : m_typeName(name), m_scopedName(scopedName), m_finishLoadedObjectFunction(finish),
          m_cleanupLoadedObjectFunction(cleanup), m_vtable(vtable), m_size(size)
    {
    }

private:
    const char* m_typeName;
    const char* m_scopedName;
    FinishLoadedObjectFunction m_finishLoadedObjectFunction;
    CleanupLoadedObjectFunction m_cleanupLoadedObjectFunction;
    const void* m_vtable;
    size_t m_size;
};

extern hkTypeInfo DAT_145b092e0;
void DAT_1419b4400(void* object, int flag);
void DAT_1419b4420(void* object);
const void* FUN_1419b4430();

// Fills in a static type-information record.
void FUN_142ae5230()
{
    new (&DAT_145b092e0) hkTypeInfo("hkbVariableValueSet", "!hkbVariableValueSet", DAT_1419b4400, DAT_1419b4420, FUN_1419b4430(), 0x40);
}
