// src/f4staging/f4blk_141930000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141936050
namespace f4m_141936050 {
// src: PC_PDB_2019 0x141936050
// Havok/Common/Serialize/TypeManager/hkTypeManager.cpp

class Dummy;
struct hkStringMapOperations;

// The class-name map: an opaque handle plus the hash/value pairs stored in it.
template <class OPS, class ALLOC>
struct hkCachedHashMap
{
    Dummy* findKey(unsigned __int64 key) const;
    hkBool isValid(Dummy* dummy) const;
    unsigned __int64 getKey(Dummy* dummy) const;
    void insert(unsigned __int64 key, unsigned __int64 value);
    char m_storage[0x18];
};

// Replaces the value held at an existing map handle.
void FUN_1417c93d0(hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map,
                   Dummy* dummy, void* value);

template <class KEY>
struct hkMultiMapOperations
{
};

template <class KEY, class VALUE, class OPS, class ALLOC>
struct hkMultiMap
{
    void insert(KEY key, VALUE value);
    char m_storage[0x10];
};

// A pool of fixed-size type records: a free chain, then a bump-allocated block.
struct hkFreeList
{
    friend struct hkTypeManager;

    void* m_freeChain;              // +0x00
    unsigned __int64 m_itemSize;    // +0x08
    char m_gap0[8];                 // +0x10
    void* m_current;                // +0x18
    char m_gap1[0x20];              // +0x20
    void* m_next;                   // +0x40
    void* m_end;                    // +0x48
    char m_gap2[0x18];              // +0x50
    unsigned __int64 m_count;       // +0x68

protected:
    void* addSpace();
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct hkTypeManager
{
    struct Type
    {
        int m_subType;              // +0x00
        Type* m_parent;             // +0x08
        const char* m_name;         // +0x10
        unsigned int calcHash() const;
    };

    Type* getClass(const char* clsName) const;
    Type* addClass(const char* clsName);

    char m_gap0[0x10];
    Type* m_homogenousClass;                                        // +0x10
    Type* m_builtInTypes[10];                                       // +0x18
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classMap; // +0x68
    hkMultiMap<unsigned __int64, unsigned __int64,
               hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator> m_typeMultiMap; // +0x80
    hkFreeList m_typeFreeList;                                      // +0x90
};

hkTypeManager::Type* hkTypeManager::addClass(char const* clsName)
{
    Type* type = getClass(clsName);
    if (type)
    {
        return type;
    }

    hkFreeList& freeList = m_typeFreeList;
    if (freeList.m_freeChain)
    {
        --freeList.m_count;
        type = static_cast<Type*>(freeList.m_freeChain);
        freeList.m_freeChain = *static_cast<void**>(static_cast<void*>(type));
    }
    else
    {
        void* slot = freeList.m_next;
        if (slot >= freeList.m_end)
        {
            slot = freeList.addSpace();
        }
        else
        {
            --freeList.m_count;
            freeList.m_next = static_cast<char*>(slot) + freeList.m_itemSize;
        }
        type = static_cast<Type*>(slot);
    }

    type->m_subType = 6;
    type->m_parent = 0;

    typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> ClassMap;
    Dummy* dummy = m_classMap.findKey(reinterpret_cast<unsigned __int64>(clsName));
    hkBool valid = m_classMap.isValid(dummy);
    const char* name;
    if (!valid)
    {
        name = hkString::strDup(clsName, DAT_14382a4d0);
        m_classMap.insert(reinterpret_cast<unsigned __int64>(name),
                          reinterpret_cast<unsigned __int64>(type));
    }
    else
    {
        name = reinterpret_cast<const char*>(m_classMap.getKey(dummy));
        FUN_1417c93d0(&m_classMap, dummy, type);
    }

    type->m_name = name;
    m_typeMultiMap.insert(static_cast<unsigned __int64>(type->calcHash()),
                          reinterpret_cast<unsigned __int64>(type));
    return type;
}
}   // namespace f4m_141936050

// @f4 0x141936170
namespace f4m_141936170 {
// src: PC_PDB_2019 0x141936170 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_14382a4d0[];
uint64_t FUN_1417c8d60(uint8_t*, uint8_t*);
uint8_t* FUN_141654ea0(uint8_t*, uint8_t*);
uint8_t* FUN_1417c8ad0(uint8_t*, uint64_t);
uint8_t* FUN_1419365d0(uint8_t*, uint8_t*);
void FUN_141654f60(uint8_t*, uint8_t*);
void FUN_1417c8ee0(uint8_t*, uint64_t, uint64_t);
void FUN_1417c90b0(uint8_t*, uint8_t*, uint8_t*);
void FUN_1417c91b0(uint8_t*, uint8_t*);
void FUN_1417c93d0(uint8_t*, uint8_t*, uint8_t*);

void FUN_141936170(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t h20;
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* v7;
    uint8_t* r0;
    uint8_t* r1;
    uint8_t* r2;
    uint64_t r3;
    uint8_t* r4;
    uint8_t* r5;
    uint64_t r6;
    r0 = FUN_1419365d0(self, a1);
    if (((uint64_t)r0 != (uint64_t)0)) {
        r1 = FUN_1419365d0(self, a2);
        if (((uint64_t)r1 == (uint64_t)0)) {
            r2 = FUN_1417c8ad0((self + 0x68), (uint64_t)a1);
            FUN_1417c90b0((self + 0x68), (uint8_t*)&h20, r2);
            if ((h20 != (uint8_t)0x0)) {
                r3 = FUN_1417c8d60((self + 0x68), r2);
                FUN_141654f60((uint8_t*)r3, DAT_14382a4d0);
                FUN_1417c91b0((self + 0x68), r2);
            }
            r4 = FUN_1417c8ad0((self + 0x68), (uint64_t)a2);
            FUN_1417c90b0((self + 0x68), (uint8_t*)&h20, r4);
            if ((h20 == (uint8_t)0x0)) {
                r5 = FUN_141654ea0(a2, DAT_14382a4d0);
                FUN_1417c8ee0((self + 0x68), (uint64_t)r5, (uint64_t)r0);
                v0 = r5;
            } else {
                r6 = FUN_1417c8d60((self + 0x68), r4);
                FUN_1417c93d0((self + 0x68), r4, r0);
                v0 = (uint8_t*)r6;
            }
            *(uint64_t*)(r0 + 0x10) = (uint64_t)v0;
            v1 = r4;
            v2 = v0;
            v3 = (self + 0x68);
        } else {
            v1 = a1;
            v2 = a2;
            v3 = self;
        }
        v4 = v1;
        v5 = v2;
        v6 = v3;
        v7 = r0;
    } else {
        v4 = a1;
        v5 = a2;
        v6 = self;
        v7 = 0;
    }
}
}   // namespace f4m_141936170

// @f4 0x141936290
namespace f4m_141936290 {
// src: PC_PDB_2019 0x141936290
// hkTypeManager::findTypesUsingClass
// Havok/Common/Serialize/TypeManager/hkTypeManager.cpp

class hkTypeManager : public hkReferencedObject
{
public:
    struct Type
    {
        int m_subType;          // +0x00
        Type* m_parent;         // +0x08
        void* m_extra;          // +0x10
        Type* findTerminal();
    };

    Type* m_homogenousClass;                                // +0x10
    Type* m_builtInTypes[10];                               // +0x18 .. +0x68
    char m_classMap[24];                                    // +0x68 .. +0x80
    hkPointerMap<unsigned int, Type*> m_typeMultiMap;       // +0x80

    void findTypesUsingClass(Type* clsType,
                             hkArray<Type*, hkContainerHeapAllocator>& types);
};

void hkTypeManager::findTypesUsingClass(Type* clsType,
                                        hkArray<Type*, hkContainerHeapAllocator>& types)
{
    types.clear();

    hkPointerMap<unsigned int, Type*>::Iterator it = m_typeMultiMap.getIterator();
    while (m_typeMultiMap.isValid(it))
    {
        Type* t = m_typeMultiMap.getValue(it);
        if (t->findTerminal() == clsType)
        {
            types.pushBack(t);
        }
        it = m_typeMultiMap.getNext(it);
    }
}
}   // namespace f4m_141936290

// @f4 0x1419363c0
namespace f4m_1419363c0 {
// hkTypeManager::removeClass  // src: PC_PDB_2019 0x1419363c0
//
// The Havok serialization type manager keeps one record per registered type: the record is indexed by the type's hash in
// a multimap and the class name is indexed in a string map. Removing a class detaches every type that belongs to it,
// drops the class name from the string map and releases the two working arrays.
// The declarations below are the layouts this unit works with.

// src: Havok Content Tools 2012.1.0
typedef unsigned int hkUint32;
typedef unsigned __int64 hkUint64;

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator() {}
	virtual void* blockAlloc( int numBytes ) = 0;
	virtual void blockFree( void* p, int numBytes ) = 0;
	virtual void* bufAlloc( int& reqSize, int alignment ) = 0;
	virtual void bufFree( void* p, int numBytes ) = 0;
	virtual void* bufRealloc( void* p, int numBytes, int& newSize ) = 0;
};

struct hkContainerHeapAllocator
{
	// The heap allocator of the serialization containers.  // src: PC_PDB_2019 0x142dbcf68 (vtable)
	class Allocator : public hkMemoryAllocator
	{
	public:
		void* blockAlloc( int numBytes );
		void blockFree( void* p, int numBytes );
		void* bufAlloc( int& reqSize, int alignment );
		void bufFree( void* p, int numBytes );
		void* bufRealloc( void* p, int numBytes, int& newSize );
	};

	static hkMemoryAllocator& getAllocator();
};

// The one allocator the serialization containers share.  // src: PC_PDB_2019 0x14382a4d0
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::getAllocator()
{
	return DAT_14382a4d0;
}

// The result code of an operation that can run out of memory.
struct hkResult
{
	enum Result
	{
		RESULT_OK,
		RESULT_FAILURE
	};

	hkResult( Result r = RESULT_OK ) : m_result( r ) {}
	hkResult( const hkResult& r ) : m_result( r.m_result ) {}
	hkResult& operator=( const hkResult& r )
	{
		m_result = r.m_result;
		return *this;
	}

	Result m_result;
};

// A boolean that Havok passes by value.
class hkBool
{
public:
	hkBool() : m_bool( 0 ) {}
	hkBool( bool b ) : m_bool( b ) {}
	hkBool( const hkBool& b ) : m_bool( b.m_bool ) {}

	operator bool() const { return m_bool != 0; }

	unsigned char m_bool;
};

// The element a hash map hands out in place of a key.
class Dummy;

// The larger of two values.
template <typename T>
T hkMax( T a, T b )
{
	return a < b ? b : a;
}

class hkArrayUtil
{
public:
	static hkResult _reserve( hkMemoryAllocator& allocator, void* array, int numElements, int sizeElem );
};

namespace hkString
{
	void strFree( char* str, hkMemoryAllocator& allocator );
}

// The operations of a map whose keys are the addresses of stored strings.
struct hkStringMapOperations
{
	typedef hkUint64 Key;
};

template <typename KEY>
struct hkMultiMapOperations
{
};

// The map keyed by class name: keys are text the map owns, addressed as integers.
template <typename OPS, typename ALLOCATOR>
class hkCachedHashMap
{
public:
	Dummy* findKey( typename OPS::Key key ) const;
	hkUint64 getKey( Dummy* key ) const;
	hkBool isValid( Dummy* key ) const;
	void remove( Dummy* key );

	void* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// A map from a hash to the types that carry it.
template <typename KEY, typename VALUE, typename OPS, typename ALLOCATOR>
class hkMultiMap
{
public:
	hkResult remove( KEY key, VALUE value );

	void* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// A plain block of elements; this unit hands the block back itself instead of running a destructor.
template <typename T, typename ALLOCATOR>
class hkArray
{
public:
	int getSize() const { return m_size; }

	void setSize( int numElements )
	{
		int capacity = m_capacityAndFlags & 0x3fffffff;
		int needed = hkMax( numElements, capacity * 2 );
		if ( capacity < numElements )
		{
			hkArrayUtil::_reserve( ALLOCATOR::getAllocator(), this, needed, sizeof( T ) );
		}
		m_size = numElements;
	}

	T& operator[]( int i ) { return m_data[i]; }

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// The parent class of every reference-counted Havok object.
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject() {}

	unsigned short m_memSizeAndFlags;
	short m_referenceCount;
};

// A string-keyed map that keeps the text of its keys.
template <typename VALUE, typename ALLOCATOR>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOCATOR>
{
public:
	void* m_keyStorage;
};

// The element the type records are allocated from.
class hkFreeList
{
public:
	void* m_freeList;
	int m_elementSize;
	int m_numElements;
	int m_maxElements;
	int m_alignment;
	void* m_blocks;
	void* m_allocator;
};

class hkTypeManager : public hkReferencedObject
{
public:
	// A registered type: what the tag describes, the class it belongs to, and the name or object the tag refers to.
	struct Type
	{
		hkUint32 m_subType;
		Type* m_parent;
		union
		{
			void* m_pointer;
			hkUint64 m_data;
		} m_extra;

		hkUint32 calcHash() const;
	};

	void removeClass( Type* clsType );
	void findTypesUsingClass( Type* clsType, hkArray<Type*, hkContainerHeapAllocator>& types );

	Type* m_homogenousClass;
	Type* m_builtInTypes[10];
	hkStorageStringMap<Type*, hkContainerHeapAllocator> m_classMap;
	hkMultiMap<hkUint64, hkUint64, hkMultiMapOperations<hkUint64>, hkContainerHeapAllocator> m_typeMultiMap;
	hkFreeList m_typeFreeList;
};

// hkTypeManager::Type::getTypeName  // src: PC_PDB_2019 0x141935b80
const char* FUN_141935b80( hkTypeManager::Type* clsType );

void hkTypeManager::removeClass( Type* clsType )
{
	const char* typeName = FUN_141935b80( clsType );

	// The two working arrays of one removal: the types that belong to the class, and the hash of each of them.
	struct WorkingArrays
	{
		hkArray<Type*, hkContainerHeapAllocator> types;
		hkArray<hkUint32, hkContainerHeapAllocator> hashes;
	};

	WorkingArrays arrays;
	hkArray<Type*, hkContainerHeapAllocator>& types = arrays.types;
	hkArray<hkUint32, hkContainerHeapAllocator>& hashes = arrays.hashes;

	types.m_data = 0;
	types.m_size = 0;
	types.m_capacityAndFlags = 0x80000000;
	findTypesUsingClass( clsType, types );

	hashes.m_data = 0;
	hashes.m_size = 0;
	hashes.m_capacityAndFlags = 0x80000000;
	hashes.setSize( types.getSize() );

	for ( int i = 0; i < types.getSize(); ++i )
	{
		hashes.m_data[i] = types.m_data[i]->calcHash();
	}

	for ( int i = 0; i < types.getSize(); ++i )
	{
		Type* type = types[i];
		m_typeMultiMap.remove( hashes[i], (hkUint64)type );
		type->m_subType = 0;
		type->m_parent = 0;
	}

	Dummy* key = m_classMap.findKey( (hkUint64)typeName );
	{
		hkBool validResult = m_classMap.isValid( key );
		if ( validResult.m_bool )
		{
			hkString::strFree( (char*)m_classMap.getKey( key ), hkContainerHeapAllocator::getAllocator() );
			m_classMap.remove( key );
		}
	}

	hashes.m_size = 0;
	if ( hashes.m_capacityAndFlags >= 0 )
	{
		hkContainerHeapAllocator::getAllocator().bufFree( hashes.m_data, ( hashes.m_capacityAndFlags & 0x3fffffff ) * sizeof( hkUint32 ) );
	}
	hashes.m_data = 0;
	hashes.m_capacityAndFlags = 0x80000000;

	types.m_size = 0;
	if ( types.m_capacityAndFlags >= 0 )
	{
		hkContainerHeapAllocator::getAllocator().bufFree( types.m_data, ( types.m_capacityAndFlags & 0x3fffffff ) * sizeof( Type* ) );
	}
	types.m_data = 0;
	types.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1419363c0

// @f4 0x1419365d0
namespace f4m_1419365d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void FUN_1417c8e30(void*, void*, int);

void FUN_1419365d0(Object* apArg1, void* apArg2)
{
    FUN_1417c8e30(&apArg1->m68, apArg2, 0);
}
}   // namespace f4m_1419365d0

// @f4 0x1419367f0
namespace f4m_1419367f0 {
extern unsigned char DAT_14382a4d0[];

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

struct hkFreeListBlock
{
    hkFreeListBlock* m_next;
};

class hkFreeList
{
public:
    hkFreeListBlock* m_freeBlocks;
    uint8_t pad08[0x60];
    uint64_t m_numObjects;
};

extern "C" void FUN_1419e92a0(hkFreeList* list, void (__fastcall* callback)(void*, uint64_t, bool, int, void*), bool reverse, void* userData);
extern "C" int FUN_1419e8f00(hkFreeList* list);
extern "C" int FUN_1419e9100(hkFreeList* list);
extern "C" void FUN_1419376b0(void* block, uint64_t size, bool isFree, int flags, void* array);

class hkReferencedObject
{
public:
    uint8_t pad00[0x10];
};

class hkTypeManager : public hkReferencedObject
{
public:
    void* m_homogenousClass;
    void* m_builtInTypes[10];
    uint8_t pad68[0x40];
    hkFreeList m_typeFreeList;

    void garbageCollect();
};

struct hkGarbageArray
{
    hkFreeListBlock** m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419367f0
void hkTypeManager::garbageCollect()
{
    hkGarbageArray array;
    array.m_data = nullptr;
    array.m_size = 0;
    array.m_capacityAndFlags = (int)0x80000000;

    hkFreeList* list = (hkFreeList*)((uint8_t*)this + 0x90);
    FUN_1419e92a0(list, FUN_1419376b0, false, &array);

    int index = 0;
    if (array.m_size > 0)
    {
        do
        {
            hkFreeListBlock* block = array.m_data[index];
            ++index;
            ++list->m_numObjects;
            block->m_next = list->m_freeBlocks;
            list->m_freeBlocks = block;
        } while (index < array.m_size);
    }

    FUN_1419e8f00(list);
    FUN_1419e9100(list);

    int capacityAndFlags = array.m_capacityAndFlags;
    array.m_size = 0;
    if (capacityAndFlags >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(&DAT_14382a4d0)->bufFree(array.m_data, (capacityAndFlags & 0x3fffffff) * 8);
    }
}
}   // namespace f4m_1419367f0

// @f4 0x1419368c0
namespace f4m_1419368c0 {
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};

void FUN_1419374d0(void*, void*);

void FUN_1419368c0(void* apArg1, void* apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg2;
    tmp.m0 = 7;
    tmp.m10 = 0;
    FUN_1419374d0(apArg1, &tmp);
}
}   // namespace f4m_1419368c0

// @f4 0x1419368f0
namespace f4m_1419368f0 {
// Havok type-system types. The shared headers do not declare them.
// src: PC_PDB_2019 0x1419368f0

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount; // 0x08
};

class hkTypeManager : public hkReferencedObject
{
public:
    struct Type
    {
        int m_subType;             // 0x00
        Type* m_parent;            // 0x08
        unsigned long long m_extra; // 0x10
    };

    Type* makeArray(Type* parent);
    Type* _addType(const Type& type);
};

hkTypeManager::Type* hkTypeManager::makeArray(Type* parent)
{
    Type type;
    type.m_parent = parent;
    type.m_subType = 8;
    return _addType(type);
}
}   // namespace f4m_1419368f0

// @f4 0x141936920
namespace f4m_141936920 {
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
};

void FUN_1419374d0(void*, void*, int);

void FUN_141936920(void* apArg1, void* apArg2, int apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg2;
    tmp.m0 = 9;
    tmp.m10 = apArg3;
    FUN_1419374d0(apArg1, &tmp, apArg3);
}
}   // namespace f4m_141936920

// @f4 0x141936970
namespace f4m_141936970 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkTypeManager
{
public:
    struct Type;

    Type* addClass(const char* name);
    Type* makePointer(Type* type);
    Type* FUN_141936970(const char* name);
};

hkTypeManager::Type* hkTypeManager::FUN_141936970(const char* name)
{
    return makePointer(addClass(name));
}
}   // namespace f4m_141936970

// @f4 0x1419369a0
namespace f4m_1419369a0 {
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_PTR = 7,
        SUB_ARRAY = 8,
        SUB_TUPLE = 9
    };
    struct Type
    {
        SubType m_subType;
        Type* m_parent;
    };

    Type* makePointer(Type* parent);
    Type* makeArray(Type* parent);
    Type* makeTuple(Type* parent, int size);
    Type* replaceParent(Type* typeIn, Type* parent);
};

int FUN_141935b60(hkTypeManager::Type* type);

// src: PC_PDB_2019 0x1419369a0
hkTypeManager::Type* hkTypeManager::replaceParent(Type* typeIn, Type* parent)
{
    if (typeIn->m_parent == parent)
        return typeIn;
    switch (typeIn->m_subType)
    {
    case SUB_PTR:
        return makePointer(parent);
    case SUB_ARRAY:
        return makeArray(parent);
    case SUB_TUPLE:
        return makeTuple(parent, FUN_141935b60(typeIn));
    }
    return 0;
}
}   // namespace f4m_1419369a0

// @f4 0x141936b50
namespace f4m_141936b50 {
class hkTypeManager : public hkReferencedObject {
public:
    struct Type;
    enum SubType { Invalid, Void, Byte, Real, Integer, String };
    Type *m_homogenousClass;
    Type *m_builtInTypes[10];
    Type *makePointer(Type *);
    Type *makeArray(Type *);
    Type *makeTuple(Type *, int);
    Type *addClass(const char *);
    Type *parseTypeExpression(const char *typeExpression);
};

// src: PC_PDB_2019 0x141936b50
hkTypeManager::Type *hkTypeManager::parseTypeExpression(const char *typeExpression)
{
    switch (*typeExpression) {
    case '!': return m_builtInTypes[Invalid];
    case 'v': return m_builtInTypes[Void];
    case 'b': return m_builtInTypes[Byte];
    case 'r': return m_builtInTypes[Real];
    case 'i': return m_builtInTypes[Integer];
    case 's': return m_builtInTypes[String];
    case '*': return makePointer(parseTypeExpression(typeExpression + 1));
    case '[': return makeArray(parseTypeExpression(typeExpression + 2));
    case '{': {
        const char *start = typeExpression + 1;
        const char *end = start;
        while (*end >= '0' && *end <= '9')
            ++end;
        int length = static_cast<int>(end - start);
        char buffer[10];
        if (length <= 0 || length >= static_cast<int>(sizeof(buffer)) || *end != '}')
            return 0;
        hkString::strNcpy(buffer, start, length);
        buffer[length] = 0;
        int count = hkString::atoi(buffer, 0);
        return makeTuple(parseTypeExpression(end + 1), count);
    }
    case 'C': {
        const char *start = typeExpression + 1;
        const char *end = start;
        while ((*end >= 'a' && *end <= 'z') || (*end >= 'A' && *end <= 'Z') ||
               (*end >= '0' && *end <= '9') || *end == ':' || *end == '_')
            ++end;
        int length = static_cast<int>(end - start);
        char buffer[128];
        if (length <= 0 || length >= static_cast<int>(sizeof(buffer)) || *end != ';')
            return 0;
        hkString::strNcpy(buffer, start, length);
        buffer[length] = 0;
        return addClass(buffer);
    }
    default:
        return 0;
    }
}
}   // namespace f4m_141936b50

// @f4 0x141936e10
namespace f4m_141936e10 {
struct Node_141937230;

struct Node_141936e10
{
    int32_t type;
    Node_141936e10* next;
};

struct Builder_141936e10;

extern const char DAT_142c4c164;
extern const char DAT_142dd7fe4;
extern const char DAT_142dd7fe8;
extern const char DAT_142c4bf28;
extern const char DAT_142dd7fec;
extern const char DAT_142ce0210;
extern const char DAT_142dbf4ac;
extern const char DAT_142d26914;
extern const char DAT_142c4be78;
extern const char DAT_142c9c16c;
extern const char DAT_142db9554;
extern const char DAT_142db9558;

Builder_141936e10* FUN_14174d030(Builder_141936e10* builder, const char* text);
Builder_141936e10* FUN_14174d100(Builder_141936e10* builder, uint32_t value);
const char* FUN_141935b80(Node_141936e10* node);
int FUN_141935b60(Node_141937230*);

void FUN_141936e10(Node_141936e10* node, Builder_141936e10* builder)
{
    if (!node)
        return;

    do
    {
        switch (node->type)
        {
        case 0:
            FUN_14174d030(builder, &DAT_142c4c164);
            break;
        case 1:
            FUN_14174d030(builder, &DAT_142dd7fe4);
            break;
        case 2:
            FUN_14174d030(builder, &DAT_142dd7fe8);
            break;
        case 3:
            FUN_14174d030(builder, &DAT_142c4bf28);
            break;
        case 4:
            FUN_14174d030(builder, &DAT_142dd7fec);
            break;
        case 5:
            FUN_14174d030(builder, &DAT_142ce0210);
            break;
        case 6:
        {
            const char* name = FUN_141935b80(node);
            Builder_141936e10* result = FUN_14174d030(builder, &DAT_142dbf4ac);
            result = FUN_14174d030(result, name);
            FUN_14174d030(result, &DAT_142d26914);
            break;
        }
        case 7:
            FUN_14174d030(builder, &DAT_142c4be78);
            break;
        case 8:
            FUN_14174d030(builder, &DAT_142c9c16c);
            break;
        case 9:
        {
            uint32_t value = FUN_141935b60((Node_141937230*)node);
            Builder_141936e10* result = FUN_14174d030(builder, &DAT_142db9554);
            result = FUN_14174d100(result, value);
            FUN_14174d030(result, &DAT_142db9558);
            break;
        }
        }
        node = node->next;
    } while (node);
}
}   // namespace f4m_141936e10

// @f4 0x141936f80
namespace f4m_141936f80 {
// src: PC_PDB_2019 0x141936f80
namespace hkLegacyType {
    enum Type {
        TYPE_VOID = 0,
        TYPE_BOOL = 1,
        TYPE_INT = 2,
        TYPE_REAL = 3,
        TYPE_CSTRING = 4,
        TYPE_VECTOR4 = 5,
        TYPE_QUATERNION = 6,
        TYPE_MATRIX3 = 7,
        TYPE_TRANSFORM = 8,
        TYPE_OBJECT_PTR = 9,
        TYPE_OBJECT = 10,
        FLAG_ARRAY = 0x10,
        FLAG_TUPLE = 0x20
    };
}

class hkTypeManager {
public:
    struct Type {
        int m_dummy;
    };

    Type* addClass(const char* className);
    Type* makePointer(Type* type);
    Type* makeArray(Type* type);
    Type* makeTuple(Type* type, int size);
    Type* getType(hkLegacyType::Type legacyType, const char* className, int tupleSize);

    void* m_vtbl;
    void* m_memSizeAndFlags;
    Type* m_structBase;
    void* m_reserved;
    Type* m_voidType;
    Type* m_boolType;
    Type* m_realType;
    Type* m_intType;
    Type* m_cstringType;
};

hkTypeManager::Type* hkTypeManager::getType(hkLegacyType::Type legacyType, const char* className, int tupleSize) {
    Type* type = 0;
    switch (legacyType & 0xf) {
        case 0:
            type = m_voidType;
            break;
        case 1:
            type = m_boolType;
            break;
        case 2:
            type = m_intType;
            break;
        case 3:
            type = m_realType;
            break;
        case 10:
            type = m_cstringType;
            break;
        case 4:
            type = makeTuple(m_realType, 4);
            break;
        case 5:
            type = makeTuple(m_realType, 8);
            break;
        case 6:
            type = makeTuple(m_realType, 12);
            break;
        case 7:
            type = makeTuple(m_realType, 16);
            break;
        case 8:
            if (className) {
                type = makePointer(addClass(className));
            } else {
                type = makePointer(m_structBase);
            }
            break;
        case 9:
            type = className ? addClass(className) : m_structBase;
            break;
        default:
            return 0;
    }

    if (type) {
        if (legacyType & 0x10) {
            return makeArray(type);
        }
        if (legacyType & 0x20) {
            return makeTuple(type, tupleSize);
        }
        return type;
    }
    return 0;
}
}   // namespace f4m_141936f80
