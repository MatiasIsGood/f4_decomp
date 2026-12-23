// src/f4staging/f4blk_1417d0000_5_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417d54c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417d54c0 {
// src: PDB facts layouts (hkDataObjectDict.cpp:462-474, PDB lines); shape follows the 2014 SDK-era design (InternedString value type, tracker intern)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkStringMapOperations { };
template<class T0, class T1> class hkCachedHashMap
{
public:
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;
    void insert(unsigned __int64 key, unsigned __int64 val);
    void* m_elem; int m_numElems; int m_hashMod; T0 m_ops;
};
extern "C" char* FUN_141654fb0(char const* src);   // hkString::strDup

struct InternedString
{
    InternedString() : m_cachedString(0) {}
    explicit InternedString(const char* s) : m_cachedString(s) {}
    const char* getString() const { return m_cachedString; }
    const char* m_cachedString;
};

class hkDataRefCounted { public: virtual ~hkDataRefCounted(); unsigned int m_memSizeAndExternalCount; int m_count; };
class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual void v1();
    virtual const char* getName() const;
    virtual void v3();
    virtual hkDataClassImpl* getSuperClass() const;
};
struct ObjectTracker
{
    char pad[0x78]; hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_interns;
    InternedString intern(const char* sin)
    {
        if (sin != 0)
        {
            char* s = (char*)m_interns.getWithDefault((unsigned __int64)sin, 0);
            if (s == 0)
            {
                s = FUN_141654fb0(sin);
                m_interns.insert((unsigned __int64)s, (unsigned __int64)s);
            }
            return InternedString(s);
        }
        else
        {
            return InternedString();
        }
    }
};
class hkDataWorldDict { public: virtual ~hkDataWorldDict(); virtual void a(); char pad[8]; ObjectTracker* m_tracker; };
struct InternedStringRefCountedX { char pad[0x10]; const char* m_str; const char* getString() const { return m_str; } };
class hkDataClassDict : public hkDataClassImpl
{
public:
    hkDataWorldDict* m_world;               // 0x10
    InternedStringRefCountedX* m_name;      // 0x18
    InternedString intern(const char* in) const { return m_world->m_tracker->intern(in); }
    virtual hkBool isSuperClass(const hkDataClassImpl* k) const;
};

hkBool hkDataClassDict::isSuperClass(const hkDataClassImpl* k) const
{
    const hkDataClassImpl* c = k;
    while (c)
    {
        InternedString internedClassName = intern(c->getName());
        if (internedClassName.getString() == m_name->getString())
        {
            return true;
        }
        c = c->getSuperClass();
    }
    return false;
}
}   // namespace f4m_1417d54c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
