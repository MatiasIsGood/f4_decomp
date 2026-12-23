// src/f4staging/f4blk_141930000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14193d550
namespace f4m_14193d550 {
// Source: disassembly of 0x14193d550 and 0x14193ce00 + Havok 2014.1 hkTypeManager.h, hkDataObjectDeclarations.h, hkDataObjectImpl.h, hkDataObject.h/.inl, hkDataWorldCloner.h (kit SDK copy); bodies written from the game's code

class hkDataWorld;
class hkDataClassImpl;
struct hkStridedBasicArray;

// Havok 2014.1 hkTypeManager.h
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
			__forceinline Type* getParent() const { return m_parent; }
			__forceinline SubType getSubType() const { return m_subType; }
			__forceinline hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
			__forceinline hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
			__forceinline hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }

			protected:
			SubType m_subType;
			Type* m_parent;
			union
			{
				const char* m_name;
				int m_size;
			} m_extra;
		};
};

// hkTypeManager::Type::getTupleSize (name missing from the shared map)
int FUN_141935b60(const hkTypeManager::Type* type);

// Havok 2014.1 hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
class hkDataObject_Value;
class hkDataArrayImpl;

struct hkDataObject_Handle
{
	void* p0;
	void* p1;
};

typedef hkTypeManager::Type* hkDataObject_Type;

struct hkDataClass_MemberInfo
{
	hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void *m_valuePtr;
};

// Havok 2014.1 hkDataObjectImpl.h
class hkDataRefCounted
{
	public:
		virtual ~hkDataRefCounted() {}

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

class hkDataObjectImpl : public hkDataRefCounted
{
	public:
		typedef hkDataObject_Iterator Iterator;
		typedef hkDataObject_MemberHandle MemberHandle;
		typedef hkDataObject_Handle Handle;
		typedef hkDataObject_Value Value;

		virtual Handle getHandle() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
		virtual Value accessByName(const char* name) = 0;
		virtual hkBool32 hasMember(const char* name) const = 0;
		virtual Iterator getMemberIterator() const = 0;
		virtual hkBool32 isValid(Iterator it) const = 0;
		virtual Iterator getNextMember(Iterator it) const = 0;
		virtual const char* getMemberName(Iterator it) const = 0;
		virtual const Value getMemberValue(Iterator it) const = 0;
		virtual hkDataArrayImpl* asArray(MemberHandle handle) = 0;
};
class hkDataArrayImpl : public hkDataRefCounted
{
	public:
		typedef hkDataObject_Type Type;

		virtual Type getType() const = 0;
		virtual void clear() = 0;
		virtual void reserve( int n ) = 0;
		virtual void setSize(int size) = 0;
		virtual int getSize() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
		virtual hkDataWorld* getWorld() const = 0;
		virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) = 0;
		virtual int getUnderlyingIntegerSize() const { return 0; }
		virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const { return 0; }
		virtual const hkReal* asVec(int index) const { return 0; }
		virtual void setVec(int index, const hkReal* val) {}
		virtual const char* asString(int index) const { return 0; }
		virtual void setString(int index, const char* val) {}
		virtual hkReal asReal(int index) const { return 0; }
		virtual void setReal(int index, hkReal val) {}
		virtual int asInt(int index) const { return 0; }
		virtual void setInt(int index, int val) {}
		virtual hkInt64 asInt64(int index) const { return 0; }
		virtual void setInt64(int index, hkInt64 val) {}
		virtual hkDataObjectImpl* asObject(int index) const { return 0; }
		virtual void setObject(int index, hkDataObjectImpl* val) {}
		virtual hkDataArrayImpl* asArray(int index) const { return 0; }
		virtual void setArray(int index, hkDataArrayImpl* val) {}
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

// Havok 2014.1 hkDataObject.h, hkDataObject.inl
class hkDataClass
{
	public:
		typedef hkDataClass_MemberInfo MemberInfo;

		__forceinline hkDataClass( hkDataClassImpl* impl ) : m_impl(impl) {}
		__forceinline ~hkDataClass() {}
		__forceinline int getNumMembers() const { return m_impl->getNumMembers(); }
		__forceinline void getAllMemberInfo(hkArrayBase<MemberInfo>& members) const { m_impl->getAllMemberInfo(members); }

	protected:
		hkDataClassImpl* m_impl;
};

class hkDataArray;

class hkDataObject_Value
{
	public:
		typedef hkDataObject_MemberHandle MemberHandle;

		void operator=(const hkDataObject_Value& l);
		__forceinline hkDataArray asArray() const;

		hkDataObject_Value(hkDataObjectImpl* impl, MemberHandle handle) : m_impl(impl), m_handle(handle) {}
		hkDataObjectImpl* m_impl;
		MemberHandle m_handle;
};

class hkDataObject
{
	public:
		typedef hkDataObject_Type Type;
		typedef hkDataObject_Value Value;
		__forceinline explicit hkDataObject(hkDataObjectImpl* i) : m_impl(i)
		{
			if( m_impl )
			{
				m_impl->addExternalReference();
			}
		}
		__forceinline hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
		{
			if( m_impl )
			{
				m_impl->addExternalReference();
			}
		}
		__forceinline ~hkDataObject()
		{
			if( m_impl )
			{
				m_impl->removeExternalReference();
			}
		}
		const hkDataObjectImpl* getImplementation() const { return m_impl; }
		__forceinline Value operator[](const char* name) { return m_impl->accessByName(name); }
		__forceinline const Value operator[](const char* name) const { return m_impl->accessByName(name); }

	protected:
		hkDataObjectImpl* m_impl;
};

class hkDataArray_Value
{
	public:
		typedef hkDataObject_Type Type;

		__forceinline void operator=(int i) { m_impl->setInt(m_index, i); }
		__forceinline void operator=(hkReal r) { m_impl->setReal(m_index, r); }
		__forceinline void operator=(const hkDataObject& obj) { m_impl->setObject(m_index, const_cast<hkDataObjectImpl*>(obj.getImplementation()) ); }
		__forceinline void operator=(const char* s) { m_impl->setString(m_index, s); }

		__forceinline int asInt() const { return (int)m_impl->asInt(m_index); }
		__forceinline hkReal asReal() const { return m_impl->asReal(m_index); }
		__forceinline hkDataObject asObject() const { return hkDataObject( const_cast<hkDataObjectImpl*>(m_impl->asObject(m_index)) ); }
		__forceinline hkDataArray asArray() const;
		__forceinline const char* asString() const { return m_impl->asString(m_index); }
		__forceinline const hkReal* asVec(int nreal) const { return m_impl->asVec(m_index); }
		__forceinline void setVec(const hkReal* ra, int nreal) { m_impl->setVec(m_index, ra); }

	private:
		friend class hkDataArray;
		hkDataArray_Value(hkDataArrayImpl* impl, int idx) : m_impl(impl), m_index(idx) {}
		hkDataArrayImpl* m_impl;
		int m_index;
};

class hkDataArray
{
	public:
		typedef hkDataObject::Type Type;
		typedef hkDataArray_Value Value;

		__forceinline explicit hkDataArray( hkDataArrayImpl* i ) : m_impl(i)
		{
			if( m_impl )
			{
				m_impl->addExternalReference();
			}
		}
		__forceinline ~hkDataArray()
		{
			if( m_impl )
			{
				m_impl->removeExternalReference();
			}
		}
		__forceinline int getSize() const { return m_impl->getSize(); }
		__forceinline void setSize(int n) { m_impl->setSize(n); }
		__forceinline Value operator[](int i) { return Value( m_impl, i ); }
		__forceinline const Value operator[](int i) const { return Value( m_impl, i ); }
		__forceinline Type getType() const { return m_impl->getType(); }
		__forceinline hkDataClass getClass() const { return const_cast<hkDataClassImpl*>(m_impl->getClass()); }
		__forceinline hkDataArray swizzleObjectMember(const char* name) const { return hkDataArray( m_impl->swizzleObjectMember( name ) ); }

	private:
		hkDataArrayImpl* m_impl;
};

__forceinline hkDataArray hkDataObject_Value::asArray() const
{
	return hkDataArray(m_impl->asArray(m_handle));
}

__forceinline hkDataArray hkDataArray_Value::asArray() const
{
	return hkDataArray( const_cast<hkDataArrayImpl*>(m_impl->asArray(m_index)) );
}

// Havok 2014.1 hkDataWorldCloner.h
class hkDataWorldCloner
{
	protected:
		template<typename Value>
		void copySimpleValue(Value dst, const Value& src );
		void copyArray( hkDataArray& dst, const hkDataArray& src, int arraySize);
		void copyValue( hkDataObject& dstObj, const hkDataObject& srcObj, const hkDataClass_MemberInfo& minfo );
		hkDataObject copyObject( const hkDataObject& srcObject );

	protected:
		typedef hkMap<hkDataObject_Handle, hkDataObject_Handle> Map;

		hkDataWorld& m_dstWorld;
		const hkDataWorld& m_srcWorld;
		Map m_copied;
};

// hkDataWorldCloner.cpp: copyArray comes first in the unit
// @f4-second-body 0x14193ce00
void hkDataWorldCloner::copyArray( hkDataArray& dst, const hkDataArray& src, int arraySize)
{
	hkDataObject::Type dstType = dst.getType();
	switch( dstType->getSubType() )
	{
		case hkTypeManager::SUB_TYPE_BYTE:
		case hkTypeManager::SUB_TYPE_INT:
		{
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = src[i].asInt();
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_REAL:
		{
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = src[i].asReal();
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_TUPLE:
		{
			int tupleSize = FUN_141935b60(dstType);
			if( dstType->getParent()->getSubType() == hkTypeManager::SUB_TYPE_REAL )
			{
				for( int i = 0; i < arraySize; ++i )
				{
					dst[i].setVec( src[i].asVec(tupleSize), tupleSize );
				}
			}
			else
			{
				dst.setSize(arraySize);
				for( int i = 0; i < arraySize; ++i )
				{
					hkDataArray srcChild = src[i].asArray();
					hkDataArray dstChild = dst[i].asArray();
					dstChild.setSize(tupleSize);
					copyArray(dstChild, srcChild, tupleSize);
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_ARRAY:
		{
			dst.setSize(arraySize);
			for( int i = 0; i < arraySize; ++i )
			{
				hkDataArray dstChild = dst[i].asArray();
				hkDataArray srcChild = src[i].asArray();
				dstChild.setSize(srcChild.getSize());
				copyArray(dstChild, srcChild, srcChild.getSize());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_POINTER:
		{
			dst.setSize(arraySize);
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = copyObject(src[i].asObject());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CLASS:
		{
			dst.setSize(arraySize);
			hkDataClass srcClass = src.getClass();
			int numMembers = srcClass.getNumMembers();
			hkArray<hkDataClass::MemberInfo>::Temp minfos(numMembers);
			minfos.setSizeUnchecked(numMembers);
			srcClass.getAllMemberInfo(minfos);
			for( int memberIndex = 0; memberIndex < numMembers; ++memberIndex )
			{
				const hkDataClass::MemberInfo& mi = minfos[memberIndex];
				hkTypeManager::Type* mtype = mi.m_type;
				if( mtype->getSubType() == hkTypeManager::SUB_TYPE_ARRAY ||
					(mtype->getSubType() == hkTypeManager::SUB_TYPE_TUPLE && mtype->getParent()->getSubType() != hkTypeManager::SUB_TYPE_REAL) )
				{
					hkDataArray dstChild = dst.swizzleObjectMember(mi.m_name);
					hkDataArray srcChild = src.swizzleObjectMember(mi.m_name);
					dstChild.setSize(srcChild.getSize());
					copyArray(dstChild, srcChild, srcChild.getSize());
				}
				else if( mtype->getSubType() != hkTypeManager::SUB_TYPE_VOID )
				{
					hkDataArray dstChild = dst.swizzleObjectMember(mi.m_name);
					hkDataArray srcChild = src.swizzleObjectMember(mi.m_name);
					for( int i = 0; i < arraySize; ++i )
					{
						copySimpleValue(dstChild[i], srcChild[i]);
					}
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CSTRING:
		{
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = src[i].asString();
			}
			break;
		}
		default:
		{
			break;
		}
	}
}

// src: PC_PDB_2019 0x14193d550
void hkDataWorldCloner::copyValue(hkDataObject& dstObj, const hkDataObject& srcObj, const hkDataClass_MemberInfo& minfo)
{
	hkTypeManager::Type* type = minfo.m_type;
	if (type->isTuple() && !type->getParent()->isReal())
	{
		hkDataArray srcArray = srcObj[minfo.m_name].asArray();
		hkDataArray dstArray = dstObj[minfo.m_name].asArray();
		dstArray.setSize(FUN_141935b60(minfo.m_type));
		copyArray(dstArray, srcArray, FUN_141935b60(minfo.m_type));
	}
	else if (type->isArray())
	{
		hkDataArray srcArray = srcObj[minfo.m_name].asArray();
		hkDataArray dstArray = dstObj[minfo.m_name].asArray();
		dstArray.setSize(srcArray.getSize());
		copyArray(dstArray, srcArray, srcArray.getSize());
	}
	else
	{
		copySimpleValue(dstObj[minfo.m_name], srcObj[minfo.m_name]);
	}
}
}   // namespace f4m_14193d550

// @f4 0x14193d770
namespace f4m_14193d770 {
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
class hkTypeManager {
public:
    struct Type { int m_subType; Type* findTerminal(); };
    Type* copyType(Type*);
};
extern const char* FUN_141935b80(hkTypeManager::Type*);
class hkDataClassImpl;
struct hkDataClass_MemberInfo {
    const char* m_name;
    hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
};
class hkDataClass {
public:
    struct Cinfo {
        struct Member { const char* name; hkTypeManager::Type* type; const void* valuePtr; };
        const char* name;
        int version;
        const char* parent;
        hkArray<Member> members;
    };
    hkDataClassImpl* m_impl;
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    ~hkDataClass() {}
    hkDataClass getParent() const;
    void getCinfo(Cinfo&) const;
};
class hkDataWorld;
class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    virtual const hkDataWorld* getWorld() const = 0;
    virtual const char* getName() const = 0;
    virtual int getVersion() const = 0;
    virtual hkDataClassImpl* getParent() const = 0;
    virtual bool isSuperClass(const hkDataClassImpl*) const = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int,hkDataClass_MemberInfo&) const = 0;
    virtual int getDeclaredMemberIndexByName(const char*) const = 0;
    virtual int getNumMembers() const = 0;
    virtual void getMemberInfo(int,hkDataClass_MemberInfo&) const = 0;
};
inline hkDataClass hkDataClass::getParent() const { return m_impl->getParent(); }
class hkDataWorld {
public:
    struct Operations {
        void* beforeNewClass[4];
        hkDataClassImpl* (*newClass)(hkDataWorld*, const hkDataClass::Cinfo&);
        void* objectOperations[5];
        hkDataClassImpl* (*findClass)(const hkDataWorld*, const char*);
        void* findObject;
        hkTypeManager& (*getTypeManager)(hkDataWorld*);
    } *ops;
};
struct CinfoTempAllocator {
    hkMemoryAllocator& get(const void*) const { return DAT_14382a4c8; }
};
class hkDataWorldCloner {
    hkDataWorld& m_dstWorld;
    const hkDataWorld& m_srcWorld;
protected:
    hkDataClassImpl* findDestClass(const char* classname);
};
// src: PC_PDB_2019 0x14193d770
hkDataClassImpl* hkDataWorldCloner::findDestClass(const char* classname) {
    hkDataClassImpl* existing = m_dstWorld.ops->findClass(&m_dstWorld,classname);
    if (existing) return existing;
    hkArray<hkDataClass::Cinfo,CinfoTempAllocator> cinfos;
    cinfos.reserve(10);
    for (const char* name = classname; name && !m_dstWorld.ops->findClass(&m_dstWorld,name); ) {
        hkDataClass sc(m_srcWorld.ops->findClass(&m_srcWorld,name));
        sc.getCinfo(cinfos.expandOne());
        name = sc.getParent().m_impl ? sc.getParent().m_impl->getName() : 0;
    }
    for (int i = cinfos.getSize() - 1; i >= 0; --i) {
        hkDataClass::Cinfo dstInfo;
        const hkDataClass::Cinfo& info = cinfos[i];
        dstInfo.name = info.name;
        dstInfo.version = info.version;
        dstInfo.parent = info.parent;
        const int count = info.members.getSize();
        dstInfo.members.setSize(count);
        for (int m = 0; m < count; ++m) {
            const hkDataClass::Cinfo::Member& source = info.members[m];
            hkDataClass::Cinfo::Member& member = dstInfo.members[m];
            member = source;
            member.type = m_dstWorld.ops->getTypeManager(&m_dstWorld).copyType(source.type);
        }
        m_dstWorld.ops->newClass(&m_dstWorld,dstInfo);
    }
    hkDataClassImpl* sc = m_srcWorld.ops->findClass(&m_srcWorld,classname);
    for (int i = 0; i < sc->getNumMembers(); ++i) {
        hkDataClass_MemberInfo minfo;
        sc->getMemberInfo(i,minfo);
        hkTypeManager::Type* t = minfo.m_type->findTerminal();
        if (t->m_subType == 6) findDestClass(FUN_141935b80(t));
    }
    return m_dstWorld.ops->findClass(&m_dstWorld,classname);
}
}   // namespace f4m_14193d770

// @f4 0x14193dd40
namespace f4m_14193dd40 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void bufFree(void* p, int numBytes);    // 0x20
};

extern hkMemoryAllocator DAT_14382a4c8;

struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};

struct hkDataClass_MemberInfo
{
    char data[32];
};

template <class T, class A>
class hkArray
{
public:
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            A::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDataClassImpl;

class hkDataClass
{
public:
    hkDataClass(hkDataClassImpl* impl) throw() : m_impl(impl) {}
    hkDataClassImpl* m_impl;
};

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl();
    virtual void slot1();
    virtual hkDataClassImpl* getClass() const;   // 0x10
};

class hkDataObject
{
public:
    hkDataClass getClass() const { return hkDataClass(m_impl->getClass()); }
    hkDataObjectImpl* m_impl;
};

class hkDataWorldCloner
{
protected:
    void copyObjectMembers(hkDataObject& dstObject, const hkDataObject& srcObject);
    void copyValue(hkDataObject& dstObject, const hkDataObject& srcObject, const hkDataClass_MemberInfo& info);
    void getClassMemberInfos(hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator>& out, const hkDataClass& dstClass, const hkDataClass& srcClass);
};

// src: PC_PDB_2019 0x14193dd40
void hkDataWorldCloner::copyObjectMembers(hkDataObject& dstObject, const hkDataObject& srcObject)
{
    hkDataClass dstClass = dstObject.getClass();
    hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> minfos;
    hkDataClass srcClass = srcObject.getClass();
    getClassMemberInfos(minfos, dstClass, srcClass);
    for (int i = 0; i < minfos.m_size; ++i)
        copyValue(dstObject, srcObject, minfos.m_data[i]);
}
}   // namespace f4m_14193dd40
