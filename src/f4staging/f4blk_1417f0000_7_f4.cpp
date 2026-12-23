// src/f4staging/f4blk_1417f0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417f7080
namespace f4m_1417f7080 {
class hkClass;
class hkDataClassImpl;

class hkReferencedObject
{
public:
    hkReferencedObject() throw() : m_referenceCount(1), m_memSizeAndFlags(0xffff) {}
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject() const;   // 0x18

    void addReference() const
    {
        if (m_memSizeAndFlags)
        {
            long* refAndSize = (long*)&m_referenceCount;
            long expected;
            long updated;
            do
            {
                expected = *refAndSize;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(refAndSize, updated, expected) != expected);
        }
    }

    void removeReference() const
    {
        if (m_memSizeAndFlags)
        {
            long* refAndSize = (long*)&m_referenceCount;
            long expected;
            long updated;
            do
            {
                expected = *refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr() throw() : m_pntr(0) {}
    T* m_pntr;
};

class hkClassNameRegistry : public hkReferencedObject
{
};

class hkBuiltinTypeRegistry
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual hkClassNameRegistry* getClassNameRegistry();    // 0x28

    static hkBuiltinTypeRegistry& getInstance() { return *s_instance; }
    static hkBuiltinTypeRegistry* s_instance;
};

extern hkBuiltinTypeRegistry* DAT_145b02b90;

class hkVersionPatchManager
{
public:
    class ClassWrapper : public hkReferencedObject
    {
    public:
        virtual hkDataClassImpl* wrapClass(void* world, const char* typeName) = 0;    // slot 4
    };
};

class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper
{
public:
    hkDefaultClassWrapper(const hkClassNameRegistry* nameReg);
    virtual hkDataClassImpl* wrapClass(void* world, const char* typeName);

    hkRefPtr<const hkClassNameRegistry> m_nameReg;      // 0x10
};

// src: PC_PDB_2019 0x1417f7080
hkDefaultClassWrapper::hkDefaultClassWrapper(const hkClassNameRegistry* nameReg)
{
    const hkClassNameRegistry* reg = nameReg ? nameReg : DAT_145b02b90->getClassNameRegistry();
    if (reg)
        reg->addReference();
    const hkClassNameRegistry* old = m_nameReg.m_pntr;
    if (old)
        old->removeReference();
    m_nameReg.m_pntr = reg;
}
}   // namespace f4m_1417f7080

// @f4 0x1417f7590
namespace f4m_1417f7590 {
// src: Havok 2014.1.0 SDK, hkDataObject.h (hkDataWorld, hkDataClass and hkDataObject layouts and virtual order)
// src: Havok 2014.1.0 SDK, hkDataObjectImpl.h (hkDataRefCounted reference counting)
// src: Havok 2014.1.0 SDK, hkVersionPatchManager.h (patch record layouts)
// src: Havok 2014.1.0 SDK, hkTypeManager.h (hkLegacyType and hkTypeManager::getType)

struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;

class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataWorld;

struct hkLegacyType
{
    enum Type
    {
        TYPE_VOID = 0,
        TYPE_BYTE,
        TYPE_INT,
        TYPE_REAL,
        TYPE_VEC_4,
        TYPE_VEC_8,
        TYPE_VEC_12,
        TYPE_VEC_16,
        TYPE_OBJECT,
        TYPE_STRUCT,
        TYPE_CSTRING,
        TYPE_NUM_BASIC_TYPES,
        TYPE_MASK_BASIC_TYPES = 0xf,
        TYPE_ARRAY = 0x10,
        TYPE_ARRAY_BYTE = TYPE_ARRAY | TYPE_BYTE,
        TYPE_ARRAY_INT = TYPE_ARRAY | TYPE_INT,
        TYPE_ARRAY_REAL = TYPE_ARRAY | TYPE_REAL,
        TYPE_ARRAY_VEC_4 = TYPE_ARRAY | TYPE_VEC_4,
        TYPE_ARRAY_VEC_8 = TYPE_ARRAY | TYPE_VEC_8,
        TYPE_ARRAY_VEC_12 = TYPE_ARRAY | TYPE_VEC_12,
        TYPE_ARRAY_VEC_16 = TYPE_ARRAY | TYPE_VEC_16,
        TYPE_ARRAY_OBJECT = TYPE_ARRAY | TYPE_OBJECT,
        TYPE_ARRAY_STRUCT = TYPE_ARRAY | TYPE_STRUCT,
        TYPE_ARRAY_CSTRING = TYPE_ARRAY | TYPE_CSTRING,
        TYPE_TUPLE = 0x20,
        TYPE_TUPLE_BYTE = TYPE_TUPLE | TYPE_BYTE,
        TYPE_TUPLE_INT = TYPE_TUPLE | TYPE_INT,
        TYPE_TUPLE_REAL = TYPE_TUPLE | TYPE_REAL,
        TYPE_TUPLE_VEC_4 = TYPE_TUPLE | TYPE_VEC_4,
        TYPE_TUPLE_VEC_8 = TYPE_TUPLE | TYPE_VEC_8,
        TYPE_TUPLE_VEC_12 = TYPE_TUPLE | TYPE_VEC_12,
        TYPE_TUPLE_VEC_16 = TYPE_TUPLE | TYPE_VEC_16,
        TYPE_TUPLE_OBJECT = TYPE_TUPLE | TYPE_OBJECT,
        TYPE_TUPLE_STRUCT = TYPE_TUPLE | TYPE_STRUCT,
        TYPE_TUPLE_CSTRING = TYPE_TUPLE | TYPE_CSTRING
    };
};

class hkTypeManager
{
public:
    struct Type;

    Type* getType(hkLegacyType::Type type, const char* className, int numTupleSize);
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;

    bool operator==(const hkDataObject_Handle& h) const { return p0 == h.p0 && p1 == h.p1; }
    bool operator!=(const hkDataObject_Handle& h) const { return p0 != h.p0 || p1 != h.p1; }
};

struct hkDataClass_MemberInfo
{
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}

    const char* m_name;
    const hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    hkDataRefCounted() : m_memSizeAndExternalCount(0xffff0000), m_count(0) {}

    void addReference() const
    {
        ++m_count;
    }

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }

    void addExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) + 1) & 0xFFFF);
        addReference();
    }

    void removeExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
        removeReference();
    }

    mutable hkUint32 m_memSizeAndExternalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    typedef hkDataClass_MemberInfo MemberInfo;

    virtual const hkDataWorld* getWorld() const = 0;
    virtual const char* getName() const = 0;
    virtual int getVersion() const = 0;
    virtual hkDataClassImpl* getParent() const = 0;
    virtual hkBool isSuperClass(const hkDataClassImpl* k) const = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int i, MemberInfo& info) const = 0;
    virtual int getDeclaredMemberIndexByName(const char* name) const = 0;
    virtual int getNumMembers() const = 0;
    virtual void getMemberInfo(int i, MemberInfo& info) const = 0;
    virtual int getMemberIndexByName(const char* name) const = 0;
    virtual void getAllMemberInfo(hkArrayBase<MemberInfo>& infos) const = 0;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataClass
{
public:
    typedef hkDataClass_MemberInfo MemberInfo;

    struct Cinfo
    {
        struct Member
        {
            const char* name;
            hkTypeManager::Type* type;
            const void* valuePtr;
        };
        const char* name;
        int version;
        const char* parent;
        hkArray<Member> members;
    };

    __forceinline hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    __forceinline ~hkDataClass() {}

    __forceinline int getNumMembers() const { return m_impl->getNumMembers(); }
    __forceinline void getAllMemberInfo(hkArrayBase<MemberInfo>& members) const { m_impl->getAllMemberInfo(members); }

private:
    hkDataClassImpl* m_impl;
};

class hkDataObject
{
public:
    typedef hkTypeManager::Type* Type;
    typedef hkDataObject_MemberHandle MemberHandle;
    typedef hkDataObject_Handle Handle;

    __forceinline hkDataObject() : m_impl(0) {}
    __forceinline hkDataObject(hkDataObjectImpl* i) : m_impl(i)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    __forceinline hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    __forceinline ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    void destroyMember(const char* name);

private:
    hkDataObjectImpl* m_impl;
};

class hkDataWorld : public hkReferencedObject
{
public:
    enum DataWorldType
    {
        TYPE_NATIVE,
        TYPE_DICTIONARY
    };

    virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo& cinfo) = 0;
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching = false) const = 0;
    virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass::MemberInfo& minfo) const = 0;
    virtual hkEnum<DataWorldType, hkInt32> getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual void findAllClasses(hkArray<hkDataClassImpl*>::Temp& classesOut) const = 0;
    virtual hkDataClassImpl* findClass(const char* name) const = 0;
    virtual hkDataObject findObject(const hkDataObject::Handle& handle) const = 0;
    virtual hkTypeManager& getTypeManager() = 0;
    virtual void renameClass(hkDataClass& klass, const char* newName);
    virtual void removeClass(hkDataClass& klass);
    virtual void setClassVersion(hkDataClass& klass, int newVersion);
    virtual void setClassParent(hkDataClass& klass, hkDataClass& parent);
    virtual void addClassMember(hkDataClass& klass, const char* name, hkDataObject::Type type, const void* valuePtr);
    virtual void setClassMemberDefault(hkDataClass& klass, const char* name, const void* valuePtr);
    virtual void renameClassMember(hkDataClass& klass, const char* oldName, const char* newName);
    virtual void removeClassMember(hkDataClass& klass, const char* name);
    virtual void findObjectsByBaseClass(const char* baseClassName, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;
    virtual void findObjectsByExactClass(const char* className, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;
    virtual void castObject(hkDataObject& obj, const hkDataClass& newClass);
    virtual hkDataClassImpl* copyClassFromWorld(const char* name, const hkDataWorld& worldFrom);
};

class hkVersionPatchManager
{
public:
    enum PatchType
    {
        PATCH_INVALID,
        PATCH_MEMBER_ADDED,
        PATCH_MEMBER_REMOVED,
        PATCH_MEMBER_RENAMED,
        PATCH_MEMBER_DEFAULT_SET,
        PATCH_FUNCTION,
        PATCH_CAST,
        PATCH_DEPENDS,
        PATCH_PARENT_SET,
        PATCH_END
    };

    struct PatchInfo
    {
        struct Component
        {
            PatchType type;
            const void* patch;
        };
        const char* oldName;
        const char* newName;
        hkInt32 oldVersion;
        hkInt32 newVersion;
        const Component* component;
        hkInt32 numComponent;
    };

    typedef void (*Function)(hkDataObject& o);

    struct DependsPatch
    {
        const char* name;
        hkInt32 version;
    };

    struct MemberRenamedPatch
    {
        const char* oldName;
        const char* newName;
    };

    struct MemberAddedPatch
    {
        const char* name;
        hkLegacyType::Type type;
        const char* typeName;
        hkInt32 tuples;
        const void* defaultPtr;
    };

    struct MemberRemovedPatch
    {
        const char* name;
        hkLegacyType::Type type;
        const char* typeName;
        hkInt32 tuples;
    };

    struct SetParentPatch
    {
        const char* oldParent;
        const char* newParent;
    };

    struct FunctionPatch
    {
        const char* name;
        Function function;
    };

    struct CastPatch
    {
        const char* name;
    };

    struct DefaultChangedPatch
    {
        const char* name;
        const void* defaultPtr;
    };
};

// src: Havok 2013.2.0 SDK, hkVersionPatchManager.cpp
// src: PDB 1.10.155 0x1417f7590
hkResult applyPatchesFinally(hkDataWorld& worldToUpdate, const hkArray<const hkVersionPatchManager::PatchInfo*, hkContainerHeapAllocator>& patchInfos)
{
    for (int patchIndex = 0; patchIndex < patchInfos.getSize(); ++patchIndex)
    {
        const hkVersionPatchManager::PatchInfo* pinfo = patchInfos[patchIndex];

        const char* className = pinfo->oldName ? pinfo->oldName : pinfo->newName;
        if (pinfo->oldVersion == -1)
        {
            hkDataClass::Cinfo cinfo;
            cinfo.name = className;
            cinfo.version = pinfo->newVersion;
            cinfo.parent = 0;
            if (worldToUpdate.findClass(className) != 0)
            {
                return HK_FAILURE;
            }
            worldToUpdate.newClass(cinfo);
        }
        hkDataClass klass(worldToUpdate.findClass(className));

        if (pinfo->oldName && pinfo->newName && hkString::strCmp(pinfo->oldName, pinfo->newName) != 0)
        {
            worldToUpdate.renameClass(klass, pinfo->newName);
            className = pinfo->newName;
        }
        for (int componentIndex = 0; componentIndex < pinfo->numComponent; ++componentIndex)
        {
            const hkVersionPatchManager::PatchInfo::Component& pc = pinfo->component[componentIndex];

            switch (pc.type)
            {
                case hkVersionPatchManager::PATCH_MEMBER_RENAMED:
                {
                    const hkVersionPatchManager::MemberRenamedPatch* mem = reinterpret_cast<const hkVersionPatchManager::MemberRenamedPatch*>(pc.patch);
                    worldToUpdate.renameClassMember(klass, mem->oldName, mem->newName);
                    break;
                }
                case hkVersionPatchManager::PATCH_MEMBER_ADDED:
                {
                    const hkVersionPatchManager::MemberAddedPatch* mem = reinterpret_cast<const hkVersionPatchManager::MemberAddedPatch*>(pc.patch);
                    hkDataObject::Type type = worldToUpdate.getTypeManager().getType(mem->type, mem->typeName, mem->tuples);
                    worldToUpdate.addClassMember(klass, mem->name, type, mem->defaultPtr);
                    break;
                }
                case hkVersionPatchManager::PATCH_MEMBER_REMOVED:
                {
                    const hkVersionPatchManager::MemberRemovedPatch* mem = reinterpret_cast<const hkVersionPatchManager::MemberRemovedPatch*>(pc.patch);
                    worldToUpdate.removeClassMember(klass, mem->name);
                    break;
                }
                case hkVersionPatchManager::PATCH_MEMBER_DEFAULT_SET:
                {
                    const hkVersionPatchManager::DefaultChangedPatch* mem = reinterpret_cast<const hkVersionPatchManager::DefaultChangedPatch*>(pc.patch);
                    worldToUpdate.setClassMemberDefault(klass, mem->name, mem->defaultPtr);
                    break;
                }

                case hkVersionPatchManager::PATCH_FUNCTION:
                {
                    const hkVersionPatchManager::Function func = reinterpret_cast<const hkVersionPatchManager::FunctionPatch*>(pc.patch)->function;
                    hkArray<hkDataObjectImpl*>::Temp objs;
                    worldToUpdate.findObjectsByBaseClass(className, objs);
                    for (int index = 0; index < objs.getSize(); ++index)
                    {
                        hkDataObject obj(objs[index]);
                        (*func)(obj);
                    }
                    break;
                }
                case hkVersionPatchManager::PATCH_PARENT_SET:
                {
                    const hkVersionPatchManager::SetParentPatch* spp = reinterpret_cast<const hkVersionPatchManager::SetParentPatch*>(pc.patch);
                    if (spp->oldParent)
                    {
                        hkDataClass oldP(worldToUpdate.findClass(spp->oldParent));
                        hkArray<hkDataClass_MemberInfo, hkContainerHeapAllocator> members;
                        members.setSize(oldP.getNumMembers());
                        oldP.getAllMemberInfo(members);
                        hkArray<hkDataObjectImpl*>::Temp objs;
                        worldToUpdate.findObjectsByBaseClass(className, objs);
                        for (int index = 0; index < objs.getSize(); ++index)
                        {
                            hkDataObject obj(objs[index]);
                            for (int memberIndex = 0; memberIndex < members.getSize(); ++memberIndex)
                            {
                                obj.destroyMember(members[memberIndex].m_name);
                            }
                        }
                    }
                    hkDataClass newP(spp->newParent ? worldToUpdate.findClass(spp->newParent) : 0);
                    worldToUpdate.setClassParent(klass, newP);
                    break;
                }
                case hkVersionPatchManager::PATCH_DEPENDS:
                {
                    break;
                }
                case hkVersionPatchManager::PATCH_CAST:
                {
                    const hkVersionPatchManager::CastPatch* cp = reinterpret_cast<const hkVersionPatchManager::CastPatch*>(pc.patch);
                    hkDataClass castClass(worldToUpdate.findClass(cp->name));
                    hkArray<hkDataObjectImpl*>::Temp objs;
                    worldToUpdate.findObjectsByExactClass(className, objs);
                    for (int index = 0; index < objs.getSize(); ++index)
                    {
                        hkDataObject obj(objs[index]);
                        {
                            worldToUpdate.castObject(obj, castClass);
                        }
                    }
                    break;
                }
                default:
                {
                }
            }
        }
        if (pinfo->newVersion == -1)
        {
            worldToUpdate.removeClass(klass);
        }
        else if (pinfo->oldVersion != -1 && pinfo->oldVersion != pinfo->newVersion)
        {
            worldToUpdate.setClassVersion(klass, pinfo->newVersion);
        }
    }

    return HK_SUCCESS;
}
}   // namespace f4m_1417f7590
