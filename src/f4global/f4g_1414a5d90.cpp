#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x1414a5d90 (symbol map: BShkbHkxDB::hkxDBData::Load(const void*, int); hkNativePackfileUtils::load,
//      hkClass::getName, hkArrayUtil::_reserveMore, hkContainerHeapAllocator::s_alloc; Havok 2014.1 hkResource::getContents)

class hkTypeInfoRegistry;

// hkSingleton<hkBuiltinTypeRegistry>::s_instance
class hkBuiltinTypeRegistry;
extern hkBuiltinTypeRegistry* DAT_145b02b90;

class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    virtual hkTypeInfoRegistry* getTypeInfoRegistry() = 0;

    static hkBuiltinTypeRegistry& getInstance() { return *DAT_145b02b90; }
};

// hkRootLevelContainerClass
extern const hkClass DAT_145b06ab0;

class hkClass
{
public:
    const char* getName() const;
};

class hkRootLevelContainer
{
public:
    static const hkClass& staticClass() { return DAT_145b06ab0; }
};

class hkResource : public hkReferencedObject
{
public:
    virtual void callDestructors() = 0;
    virtual void getImportsExports(void* imports, void* exports) const = 0;
    virtual const char* getContentsTypeName() const = 0;
    virtual void* getContentsPointer(const char* typeName, const hkTypeInfoRegistry* typeRegistry) const = 0;

    template <typename Type>
    Type* getContents()
    {
        const hkTypeInfoRegistry* typeRegistry = hkBuiltinTypeRegistry::getInstance().getTypeInfoRegistry();
        return static_cast<Type*>(getContentsPointer(Type::staticClass().getName(), typeRegistry));
    }
};

namespace hkNativePackfileUtils {
hkResource* load(const void* packfileData, int dataSize, const hkTypeInfoRegistry* userRegistry);
}

class BShkbHkxDB
{
public:
    // src: PC_PDB_2019 0x1414a5d90
    class hkxDBData
    {
    protected:
        void Load(const void* data, int size);

        uint8_t unk00[0x10];
        hkArray<hkResource*> m_resources;   // 10
        uint64_t unk20;
        hkRootLevelContainer* m_root;       // 28
    };
};

void BShkbHkxDB::hkxDBData::Load(const void* data, int size)
{
    const hkTypeInfoRegistry* typeRegistry = hkBuiltinTypeRegistry::getInstance().getTypeInfoRegistry();
    hkResource* resource = hkNativePackfileUtils::load(data, size, typeRegistry);
    if (resource) {
        hkRootLevelContainer* root = resource->getContents<hkRootLevelContainer>();
        if (root) {
            m_resources.pushBack(resource);
            m_root = root;
        }
    }
}
