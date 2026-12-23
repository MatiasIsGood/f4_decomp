// src/f4staging/f4blk_1417e0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417e9be0
namespace f4m_1417e9be0 {
class hkDataClassImpl;
class hkDataWorld;
struct hkDataObject_Handle;
class hkDataObjectImpl;
class hkTypeManager { public: struct Type; };
struct hkDataClass_MemberInfo {
    const char* m_name;
    hkDataClassImpl* m_owner;
    const hkTypeManager::Type* m_type;
    const void* m_valuePtr;
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
};
class hkDataObject_Value {
    hkDataObjectImpl* m_impl;
    const void* m_handle;
public:
    hkDataObject_Value(const hkDataObject_Value&);
};
class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    virtual const hkDataWorld* getWorld() const = 0;
    virtual const char* getName() const = 0;
    virtual int getVersion() const = 0;
    virtual hkDataClassImpl* getParent() const = 0;
    virtual bool isSuperClass(const hkDataClassImpl*) const = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int, hkDataClass_MemberInfo&) const = 0;
    virtual int getDeclaredMemberIndexByName(const char*) const = 0;
    virtual int getNumMembers() const = 0;
    virtual void getMemberInfo(int, hkDataClass_MemberInfo&) const = 0;
    virtual int getMemberIndexByName(const char*) const = 0;
    virtual void getAllMemberInfo(hkArrayBase<hkDataClass_MemberInfo>&) const = 0;
};
class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual hkDataObject_Value accessByName(const char*) const = 0;
};
class hkDataClass { public: const hkDataClassImpl* m_impl; };
class hkDataObject { public: hkDataObjectImpl* m_impl; };
class hkOArchive { public: int writeRaw(const void*, int); };
namespace {
class Writer {
    hkOArchive m_archive;
    char writerState[0x67];
    hkArray<hkUint8> m_packedFlags;
public:
    struct ObjectDetails { char objectInfo[16]; int flagsOffset; };
    class MemberWriteFlags : public hkArray<hkUint8,hkContainerTempAllocator> {
    public:
        MemberWriteFlags(int);
        void fromBytes(const hkUint8*,int);
    };
    void writeBinaryValue(const hkDataObject_Value&,const hkDataClass_MemberInfo&);
    void _writeMembersCommon(const hkDataObject&,const ObjectDetails&);
};
// src: PC_PDB_2019 0x1417e9be0
void Writer::_writeMembersCommon(const hkDataObject& object,const ObjectDetails& details)
{
    const hkDataClass klass = { object.m_impl->getClass() };
    int numMembers = klass.m_impl->getNumMembers();
    MemberWriteFlags flags(numMembers);
    {
        int byteCount = ((flags.getSize() + 7) & ~7) / 8;
        hkArray<hkUint8,hkContainerTempAllocator> bytes(&m_packedFlags[details.flagsOffset], byteCount, byteCount);
        m_archive.writeRaw(bytes.begin(), bytes.getSize());
        flags.fromBytes(bytes.begin(), bytes.getSize());
    }
    hkArray<hkDataClass_MemberInfo,hkContainerTempAllocator> members(numMembers);
    klass.m_impl->getAllMemberInfo(members);
    for (hkLong i = 0; i < numMembers; ++i) {
        const hkDataClass_MemberInfo& member = members.begin()[i];
        if (flags.begin()[i]) {
            hkDataObject_Value value = object.m_impl->accessByName(member.m_name);
            writeBinaryValue(value, member);
        }
    }
}
}
}   // namespace f4m_1417e9be0

// @f4 0x1417e9f30
namespace f4m_1417e9f30 {
// src: PC_PDB_2019 0x1415046e0
struct hkDataObject_Handle
{
    const void* m_object;
    const void* m_type;

    bool operator==(const hkDataObject_Handle& other) const
    {
        return other.m_object == m_object && other.m_type == m_type;
    }
};

// src: RTTI
class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl();
    virtual hkDataObject_Handle getHandle() const = 0;

    void addReference()
    {
        ++m_externalCount;
        ++m_referenceCount;
    }

    void removeReference()
    {
        --m_externalCount;
        if (--m_referenceCount == 0)
            delete this;
    }

private:
    // src: reasoned names for the wrapper count and total reference count
    unsigned short m_externalCount;
    int m_referenceCount;
};

// src: PC_PDB_2019 0x1417e9f30
class hkDataObject
{
public:
    hkDataObject(const hkDataObject& object) : m_impl(object.m_impl)
    {
        if (m_impl)
            m_impl->addReference();
    }

    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeReference();
    }

    bool isNull() const { return m_impl == 0; }

    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle nullHandle = {0, 0};
        return m_impl ? m_impl->getHandle() : nullHandle;
    }

    __forceinline void* operator new(size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }

    __forceinline void operator delete(void* object)
    {
        hkMemoryRouter::getInstance().heap().blockFree(object, sizeof(hkDataObject));
    }

private:
    hkDataObjectImpl* m_impl;
};

// src: RTTI
class hkTagfileWriter
{
public:
    class AddDataObjectListener
    {
    public:
        virtual ~AddDataObjectListener();
        virtual void reservedSlotOne() = 0;
        virtual void reservedSlotTwo() = 0;
        virtual void reservedSlotThree() = 0;
        virtual hkDataObject addDataObjectCallback(const hkDataObject& object) = 0;
    };
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4c8;
extern int FUN_1417eaac0(const void* map, hkDataObject_Handle key, int fallback);
extern unsigned int FUN_1417eac70(void* map, hkMemoryAllocator& allocator, hkDataObject_Handle key, int value);

namespace
{
    struct Writer
    {
        // src: PC_PDB_2019 0x1417eac70
        struct HandleOps;

        // src: PC_PDB_2019 0x1417e9f30
        class ListenerCache
        {
        public:
            hkDataObject callListenerAndCache(const hkDataObject& object);

        private:
            // src: reasoned names for the listener, handle lookup, and owned replacements
            hkTagfileWriter::AddDataObjectListener* m_listener;
            hkMap<hkDataObject_Handle, int, HandleOps> m_cache;
            hkArray<hkDataObject*> m_replacements;
        };
    };
}

// src: PC_PDB_2019 0x1417e9f30
hkDataObject Writer::ListenerCache::callListenerAndCache(const hkDataObject& object)
{
    if (m_listener && !object.isNull()) {
        const hkDataObject_Handle handle = object.getHandle();
        const int index = FUN_1417eaac0(&m_cache, handle, -1);
        if (index == -1) {
            hkDataObject newObject = m_listener->addDataObjectCallback(object);
            if (!(object.getHandle() == newObject.getHandle())) {
                FUN_1417eac70(&m_cache, hkContainerHeapAllocator::s_alloc, handle, m_replacements.getSize());
                hkDataObject* replacement = new hkDataObject(newObject);
                m_replacements._expandOne(DAT_14382a4c8) = replacement;
                return newObject;
            }
        } else {
            return *m_replacements[index];
        }
    }
    return object;
}
}   // namespace f4m_1417e9f30
