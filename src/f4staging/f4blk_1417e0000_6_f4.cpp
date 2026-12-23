// src/f4staging/f4blk_1417e0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417e6520
namespace f4m_1417e6520 {
struct hkLegacyType {
    // Relevant numeric codes are inferred from the serialized member dispatch.
    enum Type { TYPE_CLASS = 8, TYPE_STRUCT = 9, TYPE_TUPLE = 32 };
};
class hkTypeManager {
  public:
    struct Type;
    Type *getType(hkLegacyType::Type type, const char *className, int tupleSize);
};
class hkDataWorld;
class hkDataArrayImpl;
class hkDataObject;
class hkDataObjectImpl;
struct hkDataObject_Handle;
struct _hkDataObject_MemberHandle;
struct hkDataClass_MemberInfo;

// src: PC_PDB_2019 hkDataRefCounted
class hkDataRefCounted {
  public:
    virtual ~hkDataRefCounted();
    unsigned int m_memSizeAndExternalCount;
    int m_count;
};
// src: PC_PDB_2019 hkDataClassImpl
class hkDataClassImpl : public hkDataRefCounted {
  public:
    virtual hkDataWorld *getWorld() const = 0;
    virtual const char *getName() const = 0;
};
// src: PC_PDB_2019 hkDataClass::Cinfo
class hkDataClass {
  public:
    struct Cinfo {
        struct Member {
            const char *name;
            hkTypeManager::Type *type;
            const void *valuePtr;
        };
        const char *name;
        int version;
        const char *parent;
        hkArray<Member> members;
    };
};
// src: PC_PDB_2019 hkDataWorld
// The virtual prefix is corroborated by the dictionary world's table.
class hkDataWorld : public hkReferencedObject {
  public:
    enum DataWorldType { WORLD_NATIVE = 0, WORLD_DICTIONARY = 1 };
    virtual hkDataClassImpl *newClass(const hkDataClass::Cinfo &cinfo) = 0;
    virtual hkDataObjectImpl *newObject(const hkDataClass &klass,
                                        bool createdDuringPatching) const = 0;
    virtual hkDataArrayImpl *newArray(hkDataObject &owner, const _hkDataObject_MemberHandle *handle,
                                      const hkDataClass_MemberInfo &info) const = 0;
    virtual hkEnum<DataWorldType, int> getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual void
    findAllClasses(hkArray<hkDataClassImpl *, hkContainerTempAllocator> &classes) const = 0;
    virtual hkDataClassImpl *findClass(const char *name) const = 0;
    virtual hkDataObject findObject(const hkDataObject_Handle &handle) const = 0;
    virtual hkTypeManager &getTypeManager() = 0;
};
class hkStreamReader;
// src: PC_PDB_2019 hkIArchive
class hkIArchive : public hkReferencedObject {
    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;

  public:
    void readArrayGeneric(void *buffer, int elementSize, int count);
    char read8() {
        char value;
        readArrayGeneric(&value, 1, 1);
        return value;
    }
};

// The original Reader has translation-unit-local linkage. Its string reader's address is stable.
extern "C" const char *FUN_1417e7c80(void *reader);
namespace {
// src: PC_PDB_2019 0x1417e6520
class Reader {
    // Field names are inferred where the anonymous class has no recorded layout.
    void *m_readerState;
    hkIArchive m_archive;
    hkDataWorld *m_world;
    void *m_unmodeledState;
    hkArray<hkDataClassImpl *> m_classes;

  public:
    hkResult readClass();
};

// src: PC_PDB_2019 0x1417e6520
hkResult Reader::readClass() {
    hkDataClass::Cinfo cinfo;
    cinfo.name = FUN_1417e7c80(this);
    {
        unsigned char firstByte;
        unsigned char nextByte;
        m_archive.readArrayGeneric(&firstByte, 1, 1);
        unsigned char byte = firstByte;
        int negative = byte & 1;
        unsigned int value = (byte & ~0x80U) >> 1;
        int shift = 6;
        while (byte & 0x80U) {
            m_archive.readArrayGeneric(&nextByte, 1, 1);
            byte = nextByte;
            value |= (byte & ~0x80U) << shift;
            shift += 7;
        }
        cinfo.version =
            static_cast<int>(negative ? -static_cast<int>(value) : static_cast<int>(value));
    }
    if (m_world->getType() == hkDataWorld::WORLD_NATIVE)
        return HK_FAILURE;

    int parentIndex;
    {
        unsigned char byte = static_cast<unsigned char>(m_archive.read8());
        int negative = byte & 1;
        unsigned int value = (byte & ~0x80U) >> 1;
        int shift = 6;
        while (byte & 0x80U) {
            byte = static_cast<unsigned char>(m_archive.read8());
            value |= (byte & ~0x80U) << shift;
            shift += 7;
        }
        parentIndex =
            static_cast<int>(negative ? -static_cast<int>(value) : static_cast<int>(value));
    }
    cinfo.parent =
        parentIndex >= 0 && m_classes[parentIndex] ? m_classes[parentIndex]->getName() : 0;
    int memberCount;
    {
        unsigned char firstByte;
        unsigned char nextByte;
        m_archive.readArrayGeneric(&firstByte, 1, 1);
        unsigned char byte = firstByte;
        int negative = byte & 1;
        unsigned int value = (byte & ~0x80U) >> 1;
        int shift = 6;
        while (byte & 0x80U) {
            m_archive.readArrayGeneric(&nextByte, 1, 1);
            byte = nextByte;
            value |= (byte & ~0x80U) << shift;
            shift += 7;
        }
        memberCount =
            static_cast<int>(negative ? -static_cast<int>(value) : static_cast<int>(value));
        cinfo.members.setSize(memberCount);
    }
    for (int i = 0; i < cinfo.members.getSize(); ++i) {
        hkDataClass::Cinfo::Member &member = cinfo.members[i];
        member.name = FUN_1417e7c80(this);
        hkLegacyType::Type type;
        {
            unsigned char byte = static_cast<unsigned char>(m_archive.read8());
            int negative = byte & 1;
            unsigned int value = (byte & ~0x80U) >> 1;
            int shift = 6;
            while (byte & 0x80U) {
                byte = static_cast<unsigned char>(m_archive.read8());
                value |= (byte & ~0x80U) << shift;
                shift += 7;
            }
            type = static_cast<hkLegacyType::Type>(negative ? -static_cast<int>(value)
                                                            : static_cast<int>(value));
        }
        int tupleSize;
        if (type & hkLegacyType::TYPE_TUPLE) {
            unsigned char byte = static_cast<unsigned char>(m_archive.read8());
            int negative = byte & 1;
            unsigned int value = (byte & ~0x80U) >> 1;
            int shift = 6;
            while (byte & 0x80U) {
                byte = static_cast<unsigned char>(m_archive.read8());
                value |= (byte & ~0x80U) << shift;
                shift += 7;
            }
            if (negative)
                value = static_cast<unsigned int>(-static_cast<int>(value));
            tupleSize = static_cast<int>(value);
        } else
            tupleSize = 0;
        const char *className;
        int baseType = type & 15;
        if (baseType == hkLegacyType::TYPE_CLASS || baseType == hkLegacyType::TYPE_STRUCT) {
            className = FUN_1417e7c80(this);
            if (className)
                m_world->findClass(className);
        } else {
            className = 0;
        }
        member.type = m_world->getTypeManager().getType(type, className, tupleSize);
    }
    m_classes.pushBack(m_world->newClass(cinfo));
    return HK_SUCCESS;
}
} // namespace
static_assert(sizeof(hkIArchive) == 32, "archive layout");
static_assert(sizeof(hkDataClass::Cinfo) == 40, "class description layout");
static_assert(sizeof(hkDataClass::Cinfo::Member) == 24, "member layout");
}   // namespace f4m_1417e6520

// @f4 0x1417e6fa0
namespace f4m_1417e6fa0 {
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  explicit __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};

class hkDataClassImpl;
class hkDataRefCounted {
  public:
    virtual ~hkDataRefCounted();
    union {
        mutable hkUint32 m_memSizeAndExternalCount;
        struct {
            mutable hkUint16 m_externalCount, m_memSize;
        };
    };
    mutable int m_count;
    void addReference() const { ++m_count; }
    void removeReference() const {
        if (!--m_count)
            delete this;
    }
    void addExternalReference() const {
        ++m_externalCount;
        addReference();
    }
    void removeExternalReference() const {
        --m_externalCount;
        removeReference();
    }
};
class hkDataClass {
public:
    struct Cinfo;
    const hkDataClassImpl* m_impl;
};
class hkTypeManager {
public:
    struct Type;
};
struct hkDataClass_MemberInfo {
    const char* m_name;
    hkDataClassImpl* m_owner;
    const hkTypeManager::Type* m_type;
    const void* m_valuePtr;

    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
};

class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataWorld : public hkReferencedObject {
public:
    virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo&);
    virtual hkDataObjectImpl* newObject(const hkDataClass&, bool) const;
};
class hkDataClassImpl : public hkDataRefCounted {
public:
    typedef hkDataClass_MemberInfo MemberInfo;
    virtual hkDataWorld* getWorld() const;
    virtual const char* getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl* getParent() const;
    virtual hkBool isSuperClass(const hkDataClassImpl*) const;
    virtual int getNumDeclaredMembers() const;
    virtual void getDeclaredMemberInfo(int, MemberInfo&) const;
    virtual int getDeclaredMemberIndexByName(const char*) const;
    virtual int getNumMembers() const;
    virtual void getMemberInfo(int, MemberInfo&) const;
    virtual int getMemberIndexByName(const char*) const;
    virtual void getAllMemberInfo(hkArrayBase<MemberInfo>&) const;
};
struct hkDataObject_Handle;
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* MemberHandle;

class hkDataObject_Value {
public:
    hkDataObjectImpl* m_impl;
    MemberHandle m_handle;
    hkDataObject_Value(hkDataObjectImpl* impl, MemberHandle handle)
        : m_impl(impl), m_handle(handle) {}
};
class hkDataObjectImpl : public hkDataRefCounted {
public:
  virtual ~hkDataObjectImpl();
  virtual hkDataObject_Handle getHandle() const;
  virtual const hkDataClassImpl *getClass() const = 0;
  virtual hkDataObject_Value accessByName(const char *);
  virtual unsigned hasMember(const char *) const;
  virtual int getMemberIterator() const;
  virtual unsigned isValid(int) const;
  virtual int getNextMember(int) const;
  virtual const char *getMemberName(int) const;
  virtual const hkDataObject_Value getMemberValue(int) const;
  virtual hkDataArrayImpl *asArray(MemberHandle) = 0;
  virtual const char *asString(MemberHandle) = 0;
  virtual hkInt64 asInt(MemberHandle) = 0;
  virtual hkDataObjectImpl *asObject(MemberHandle) = 0;
  virtual const float *asVec(MemberHandle, int) = 0;
  virtual float asReal(MemberHandle) = 0;
  virtual void assign(MemberHandle, const hkDataObject_Value&);
  virtual void assign(MemberHandle, hkDataObjectImpl *);
  virtual void assign(MemberHandle, hkDataArrayImpl *);
  virtual void assign(MemberHandle, const char *);
  virtual void assign(MemberHandle, float);
  virtual void assign(MemberHandle, hkHalf);
  virtual void assign(MemberHandle, const float *, int);
  virtual void assign(MemberHandle, int);
  virtual void assign(MemberHandle, hkInt64);
  virtual void getMemberInfo(MemberHandle, hkDataClass_MemberInfo&);
  virtual hkBool32 isSet(MemberHandle);
  virtual hkBool32 createdDuringPatching() const;
  virtual void destroy();
  virtual void destroyMember(const char*);
  virtual void getAllMemberHandles(hkArrayBase<MemberHandle>&) const;
};
class hkDataObject {
  public:
    hkDataObjectImpl *m_impl;
    hkDataObject(hkDataObjectImpl *impl = 0) : m_impl(impl) {
        if (impl)
            impl->addExternalReference();
    }
    hkDataObject(const hkDataObject &obj) : m_impl(obj.m_impl) {
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataObject() {
        if (m_impl)
            m_impl->removeExternalReference();
    }
};

class hkStreamReader;
class hkIArchive : public hkReferencedObject {
  hkStreamReader *m_streamReader;
  hkBool m_byteSwap;

public:
  void readArrayGeneric(void *, int, int);
  unsigned char read8() {
    unsigned char byte;
    readArrayGeneric(&byte, 1, 1);
    return byte;
  }
};
namespace hkBinaryTagfile {
enum TagType {
    TAG_INVALID = -1,
    TAG_FILE_INFO = 1,
    TAG_METADATA,
    TAG_OBJECT,
    TAG_OBJECT_REMEMBER,
    TAG_OBJECT_BACKREF,
    TAG_OBJECT_NULL,
    TAG_FILE_END
};
}

class hkStridedBasicArray;
class hkDataArrayImpl : public hkDataRefCounted {
public:
    virtual const hkTypeManager::Type* getType() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual int getSize() const;
    virtual const hkDataClassImpl* getClass() const;
    virtual hkDataWorld* getWorld() const;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray&);
    virtual int getUnderlyingIntegerSize() const;
    virtual hkDataArrayImpl* swizzleObjectMember(const char*) const;
    virtual const float* asVec(int) const;
    virtual void setVec(int, const float*);
    virtual const char* asString(int) const;
    virtual void setString(int, const char*);
    virtual float asReal(int) const;
    virtual void setReal(int, float);
    virtual int asInt(int) const;
    virtual void setInt(int, int);
    virtual hkInt64 asInt64(int) const;
    virtual void setInt64(int, hkInt64);
    virtual hkDataObjectImpl* asObject(int) const;
    virtual void setObject(int, hkDataObjectImpl*);
};
class hkDataArray_Value {
public:
    hkDataArrayImpl* m_impl;
    int m_index;
};
extern const char DAT_142dc9c78[], DAT_142dc9ca8[];
namespace {
class Reader {
public:
    class ForwardReferences {
    public:
        hkArray<hkDataArray_Value> m_arrayValues;
        hkArray<hkDataObject_Value> m_objectValues;
        ~ForwardReferences();
        static __forceinline void operator delete(void* memory) {
            hkMemoryRouter::getInstance().heap().blockFree(memory, sizeof(ForwardReferences));
        }
    };

    int m_version;
    hkIArchive m_archive;
    hkDataWorld* m_world;
    int m_headerFlags;
    hkArray<hkDataClassImpl*> m_classes;
    hkArray<char*> m_strings;
    int m_numPreviousStrings;
    hkArray<hkDataObjectImpl*> m_rememberedObjects;
    hkPointerMap<int, ForwardReferences*> m_pending;

    void readBitfield(int, hkLocalArray<hkUint8>&);
    void readBinaryValue(hkDataObject_Value, const hkDataClass_MemberInfo&);
    hkDataObject readObjectTopLevel(hkBinaryTagfile::TagType, const hkDataClassImpl*);

    __forceinline int readInt() {
        unsigned byte = m_archive.read8();
        int negative = byte & 1;
        unsigned magnitude = (byte & ~128u) >> 1;
        int shift = 6;
        while (byte & 128) {
            byte = m_archive.read8();
            magnitude |= (byte & ~128u) << shift;
            shift += 7;
        }
        if (negative)
            magnitude = 0u - magnitude;
        return static_cast<int>(magnitude);
    }
};

}

// The pending list and the object arrive as separate pointers, with the list first.
// @f4-second-body 0x1417e5560
void FUN_1417e5560(Reader::ForwardReferences* pending, hkDataObject& object) {
    for (int i = 0; i < pending->m_arrayValues.getSize(); ++i) {
        hkDataArray_Value& entry = pending->m_arrayValues[i];
        entry.m_impl->setObject(entry.m_index, object.m_impl);
    }
    for (int i = 0; i < pending->m_objectValues.getSize(); ++i) {
        hkDataObject_Value& entry = pending->m_objectValues[i];
        entry.m_impl->assign(entry.m_handle, object.m_impl);
    }
}

namespace {
// src: PC_PDB_2019 0x1417e6fa0
hkDataObject Reader::readObjectTopLevel(hkBinaryTagfile::TagType objectTag,
                                        const hkDataClassImpl* klassImpl) {
    using namespace hkBinaryTagfile;
    if (!objectTag)
        objectTag = static_cast<TagType>(readInt());
    if (objectTag == TAG_OBJECT_BACKREF)
        return m_rememberedObjects[readInt()];
    if (objectTag == TAG_OBJECT_NULL)
        return hkDataObject();

    if (!klassImpl)
        klassImpl = m_classes[readInt()];
    hkDataClass klass = {klassImpl};
    int numMembers = klassImpl->getNumMembers();
    // The table stores a borrowed reference. The returned object owns the external reference.
    struct ObjectRef { hkDataObjectImpl* m_impl; };
    const ObjectRef created = {m_world->newObject(klass, false)};
    hkDataObject object(created.m_impl);
    switch (objectTag) {
    case TAG_OBJECT:
        break;
    case TAG_OBJECT_REMEMBER: {
        int index = m_rememberedObjects.getSize();
        m_rememberedObjects.pushBack(created.m_impl);
        hkPointerMap<int, ForwardReferences*>::Iterator it = m_pending.findKey(index);
        if (m_pending.isValid(it)) {
            ForwardReferences* pending = m_pending.getValue(it);
            FUN_1417e5560(pending, object);
            delete pending;
            m_pending.remove(it);
        }
        break;
    }
    default: {
        char message[512];
        hkErrStream error(message, sizeof(message));
        error << DAT_142dc9ca8;
        if (hkError::messageError(0x484994d5, message, DAT_142dc9c78, 716))
            __debugbreak();
        break;
    }
    }

    hkLocalArray<hkUint8> present(128);
    readBitfield(numMembers, present);
    hkLocalArray<hkDataClass_MemberInfo> members(numMembers);
    members.setSizeUnchecked(numMembers);
    klass.m_impl->getAllMemberInfo(members);
    hkLocalArray<MemberHandle> handles(numMembers);
    handles.setSizeUnchecked(numMembers);
    object.m_impl->getAllMemberHandles(handles);
    for (int i = 0; i < numMembers; ++i) {
        if (present[i])
            readBinaryValue(hkDataObject_Value(object.m_impl, handles[i]), members[i]);
    }
    return object;
}
}
}   // namespace f4m_1417e6fa0
