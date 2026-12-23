// src/f4staging/f4blk_140050000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14005d7e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14005d7e0 {
// src: Havok 2014.1 SDK (hk2014_1_0_r1) Source/Common/Serialize/Util/hkSerializeUtil.inl:33 (loadObject<T>(const void*, int, ErrorDetails*)),
// Source/Common/Serialize/Resource/hkObjectResource.h:48 (stealContents<T>); types and slots from the PDB/listing.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkTypeInfoRegistry;
class hkClass { public: const char* getName() const throw(); };

// src: Source/Common/Serialize/Util/hkBuiltinTypeRegistry.h:21-27
class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    virtual hkTypeInfoRegistry* getTypeInfoRegistry() throw();   // +0x20
    inline hkTypeInfoRegistry* getLoadedObjectRegistry() { return getTypeInfoRegistry(); }
};
extern hkBuiltinTypeRegistry* DAT_145b02b90;   // hkBuiltinTypeRegistry::s_instance

class hkObjectResource : public hkReferencedObject
{
public:
    virtual const char* getName() const;                 // slot 4
    virtual void callDestructors();                      // 5
    virtual void getImportsExports();                    // 6
    virtual void* getContentsPointer(const char* typeName, const hkTypeInfoRegistry* r) const;  // 7
    virtual const char* getContentsTypeName() const;     // 8
    virtual void* stealContentsPointer(const char* typeName, const hkTypeInfoRegistry* r) throw();      // 9
};

class hknpShape;
extern "C" const hkClass* FUN_1414d8420() throw();   // hknpShape::staticClass

namespace hkSerializeUtil
{
    struct ErrorDetails;
    struct LoadOptions
    {
        int m_storage; const void* m_classNameReg; const void* m_typeInfoReg;
        LoadOptions(int b = 0) : m_storage(b), m_classNameReg(0), m_typeInfoReg(0) {}
    };
    hkObjectResource* loadOnHeap(const void* buf, int buflen, ErrorDetails* errorOut, LoadOptions options = LoadOptions()) throw();
}

hknpShape* FUN_14005d7e0(const void* buf, int bufLen, hkSerializeUtil::ErrorDetails* errorOut) throw()
{
    hkRefPtr<hkObjectResource> res; res.setAndDontIncrementRefCount(hkSerializeUtil::loadOnHeap(buf, bufLen, errorOut));
    if (res)
    {
        const hkTypeInfoRegistry* reg = DAT_145b02b90->getLoadedObjectRegistry();
        return (hknpShape*)res->stealContentsPointer(FUN_1414d8420()->getName(), reg);
    }
    return 0;
}


}   // namespace f4m_14005d7e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
