// src/f4staging/f4blk_141ab0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141abd050
namespace f4m_141abd050 {
class hkTrackerTypeTreeNode;

struct hkTrackerLayoutBlock
{
    const hkTrackerTypeTreeNode* m_type;    // 0x00
    const void* m_start;                    // 0x08
    uint64_t m_size;                        // 0x10
    int m_arraySize;                        // 0x18
};

struct hkContainerTempAllocator;
template <class T, class A>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkTrackerLayoutCalculator
{
public:
    void getReferences(hkTrackerLayoutBlock* block, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
    void getReferencesRecursive(hkTrackerLayoutBlock* block, const void* start, const hkTrackerTypeTreeNode* type, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
    uint64_t calcTypeSize(const hkTrackerTypeTreeNode* type);
};

// src: PC_PDB_2019 0x141abd050
void hkTrackerLayoutCalculator::getReferences(hkTrackerLayoutBlock* block, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks)
{
    if (block->m_arraySize > 1)
    {
        uint64_t size = calcTypeSize(block->m_type);
        const char* cur = (const char*)block->m_start;
        for (int i = 0; i < block->m_arraySize; ++i)
        {
            getReferencesRecursive(block, cur, block->m_type, newBlocks);
            cur += size;
        }
    }
    else
    {
        getReferencesRecursive(block, block->m_start, block->m_type, newBlocks);
    }
}
}   // namespace f4m_141abd050

// @f4 0x141abd350
namespace f4m_141abd350 {
class hkTrackerTypeTreeNode;

// Havok 2014.1 hkTrackerTypeTreeCache.h
class hkTrackerTypeTreeCache : public hkReferencedObject
{
};

// Havok 2014.1 hkStringMap.h
struct hkStringMapOperations
{
};

// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	public:

		typedef class Dummy* Iterator;

		Iterator getIterator() const;
		hkUlong getKey( Iterator i ) const;
		hkUlong getValue( Iterator i ) const;
		Iterator getNext( Iterator i ) const;
		hkBool isValid( Iterator i ) const;
		void clear();

	protected:

		struct Elem
		{
			hkUlong hash;
			hkUlong key;
			hkUlong value;
		};

		Elem* m_elem;
		int m_numElems;
		int m_hashMod;
		Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
	public:

		typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

		Iterator getIterator() const
		{
			return m_map.getIterator();
		}

		V getValue( Iterator i ) const
		{
			return (V)m_map.getValue(i);
		}

		Iterator getNext( Iterator i ) const
		{
			return m_map.getNext(i);
		}

		hkBool isValid( Iterator i ) const
		{
			return m_map.isValid(i);
		}

		void clear()
		{
			m_map.clear();
		}

	protected:

		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkStorageStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
	public:

		typedef typename hkStringMap<V>::Iterator Iterator;

		void clear()
		{
			for( Iterator it = hkStringMap<V,Allocator>::getIterator(); hkStringMap<V,Allocator>::isValid(it); it = hkStringMap<V,Allocator>::getNext(it) )
			{
				char* k = (char*)this->m_map.getKey(it);
				hkString::strFree( k, Allocator().get(this) );
			}
			hkStringMap<V,Allocator>::clear();
		}
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerTypeLayout : public hkReferencedObject
{
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerLayoutHandler : public hkReferencedObject
{
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerLayoutCalculator : public hkReferencedObject
{
	public:

		typedef hkTrackerTypeTreeNode Node;

		void clear();

	protected:

		hkPointerMap<const Node*, const hkTrackerTypeLayout*> m_layoutMap;
		hkPointerMap<const Node*, int> m_reportedType;

		hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;
		hkStorageStringMap<hkTrackerLayoutHandler*> m_handlers;

		hkPointerMap<const Node*, hk_size_t> m_sizeMap;
};

// src: PC_PDB_2019 0x141abd350
void hkTrackerLayoutCalculator::clear()
{
	{
		hkStorageStringMap<hkTrackerLayoutHandler*>::Iterator iter = m_handlers.getIterator();
		for (; m_handlers.isValid(iter); iter = m_handlers.getNext(iter))
		{
			hkTrackerLayoutHandler* handler = m_handlers.getValue(iter);
			handler->removeReference();
		}
		m_handlers.clear();
	}
	{
		hkPointerMap<const Node*, const hkTrackerTypeLayout*>::Iterator iter = m_layoutMap.getIterator();
		for (; m_layoutMap.isValid(iter); iter = m_layoutMap.getNext(iter))
		{
			const hkTrackerTypeLayout* layout = m_layoutMap.getValue(iter);
			layout->removeReference();
		}
		m_layoutMap.clear();
	}
}
}   // namespace f4m_141abd350

// @f4 0x141abd540
namespace f4m_141abd540 {
struct hkSubString {
    const char* m_start;
    const char* m_end;
};

struct hkTrackerLayoutTypeInfo {
    hk_size_t m_size;
    hk_size_t m_alignment;
};

class hkTrackerTypeTreeNode {
public:
    enum Type {
        TYPE_CLASS = 3,
        TYPE_NAMED = 16,
        TYPE_STRUCT = 18,
        TYPE_ARRAY = 19,
    };
    Type m_type;
    hkSubString m_name;
    int m_dimension;
    const hkTrackerTypeTreeNode* m_contains;
};

class hkTrackerLayoutCalculator;

class hkTrackerLayoutHandler {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* type, hkTrackerLayoutCalculator* calc) = 0;
};

class hkTrackerLayoutCalculator {
public:
    char pad[0x50];
    hkMapBase<hkUint64, hkUint64> m_sizeMap;

    static hk_size_t calcBasicSize(hkTrackerTypeTreeNode::Type type);
    hkTrackerLayoutHandler* getHandler(const hkSubString& name) const;
    hkResult calcTypeInfo(const hkTrackerTypeTreeNode* type, hkTrackerLayoutTypeInfo& info);
protected:
    hk_size_t _calcTypeSizeFromMember(const hkTrackerTypeTreeNode* type);
public:
    hk_size_t FUN_141abd540(const hkTrackerTypeTreeNode* type);
};

hk_size_t hkTrackerLayoutCalculator::FUN_141abd540(const hkTrackerTypeTreeNode* type) {
    hk_size_t size = calcBasicSize(type->m_type);
    if (size) {
        return size;
    }
    size = m_sizeMap.getWithDefault((hkUint64)type, 0);
    if (size) {
        return size;
    }
    switch (type->m_type) {
        case hkTrackerTypeTreeNode::TYPE_ARRAY:
            return FUN_141abd540(type->m_contains) * type->m_dimension;
        case hkTrackerTypeTreeNode::TYPE_CLASS:
        case hkTrackerTypeTreeNode::TYPE_NAMED:
        case hkTrackerTypeTreeNode::TYPE_STRUCT: {
            hkTrackerLayoutHandler* handler = getHandler(type->m_name);
            if (handler) {
                size = handler->getSize(type, this);
                m_sizeMap.insert(hkContainerHeapAllocator::s_alloc, (hkUint64)type, size);
                return size;
            }
            hkTrackerLayoutTypeInfo info;
            hkResult res = calcTypeInfo(type, info);
            if (res == HK_SUCCESS) {
                return info.m_size;
            }
            size = _calcTypeSizeFromMember(type);
            if (size) {
                m_sizeMap.insert(hkContainerHeapAllocator::s_alloc, (hkUint64)type, size);
                return size;
            }
            return 0;
        }
        default:
            return 0;
    }
}
}   // namespace f4m_141abd540

// @f4 0x141abd670
namespace f4m_141abd670 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

extern unsigned char DAT_14382a4d0[];
void FUN_1416dca50(void*, void*, void*, void*);

void FUN_141abd670(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_1416dca50(&apArg1->m50, DAT_14382a4d0, apArg2, apArg3);
}
}   // namespace f4m_141abd670

// @f4 0x141abd690
namespace f4m_141abd690 {
class hkTrackerTypeTreeNode {
public:
  enum Type {
    Pointer = 1,
    Reference,
    ClassTemplate,
    Named = 16,
    Class = 18,
    Array
  };
  Type m_type;
  const char *m_nameStart;
  const char *m_nameEnd;
  int m_dimension;
  const hkTrackerTypeTreeNode *m_contains;
};

class hkTrackerTypeLayout : public hkReferencedObject {
public:
  struct Member {
    const hkTrackerTypeTreeNode *m_type;
    unsigned short m_offset, m_size;
    const char *m_name;
    int m_flags;
  };
  const hkTrackerTypeTreeNode *m_type;
  hkArray<Member> m_members;
};

class hkTrackerLayoutCalculator {
public:
  const hkTrackerTypeLayout *getLayout(const hkTrackerTypeTreeNode *);
  hk_size_t calcTypeSize(const hkTrackerTypeTreeNode *);
  void calcMembers(const hkTrackerTypeTreeNode *, hk_size_t,
                   hkArray<hkTrackerTypeLayout::Member> &, int, int);
};

// src: PC_PDB_2019 0x141abd690
void hkTrackerLayoutCalculator::calcMembers(
    const hkTrackerTypeTreeNode *type, hk_size_t size,
    hkArray<hkTrackerTypeLayout::Member> &membersOut, int baseIndex,
    int flags) {
  if (!type) {
    hkTrackerTypeLayout::Member &member = membersOut.expandOne();
    member.m_name = 0;
    member.m_offset = (unsigned short)baseIndex;
    member.m_type = 0;
    member.m_size = (unsigned short)size;
    member.m_flags = flags;
    return;
  }
  switch (type->m_type) {
  case hkTrackerTypeTreeNode::Named:
  case hkTrackerTypeTreeNode::Class:
  case hkTrackerTypeTreeNode::ClassTemplate:
    if (const hkTrackerTypeLayout *layout = getLayout(type)) {
      for (int i = 0; i < layout->m_members.getSize(); ++i) {
        const hkTrackerTypeLayout::Member &member = layout->m_members[i];
        calcMembers(member.m_type, member.m_size, membersOut,
                    baseIndex + member.m_offset, flags | member.m_flags);
      }
    }
    break;
  case hkTrackerTypeTreeNode::Pointer:
  case hkTrackerTypeTreeNode::Reference: {
    hkTrackerTypeLayout::Member &member = membersOut.expandOne();
    member.m_name = 0;
    member.m_offset = (unsigned short)baseIndex;
    member.m_type = type;
    member.m_size = sizeof(void *);
    member.m_flags = flags;
    break;
  }
  case hkTrackerTypeTreeNode::Array: {
    const int count = type->m_dimension;
    const hkTrackerTypeTreeNode *element = type->m_contains;
    const hk_size_t stride = calcTypeSize(element);
    if (stride >= sizeof(void *)) {
      int offset = baseIndex;
      for (int i = 0; i < count; ++i) {
        calcMembers(element, stride, membersOut, offset, flags);
        offset += (int)stride;
      }
    }
    break;
  }
  }
}
}   // namespace f4m_141abd690

// @f4 0x141abd8e0
namespace f4m_141abd8e0 {
// src: PC_PDB_2019 0x141abd8e0

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkMemoryAllocator DAT_14382a4c8;

struct hkContainerTempAllocator {
    static inline hkMemoryAllocator& get() {
        return DAT_14382a4c8;
    }
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {};

class hkStringBuf {
public:
    char* m_string;
    int m_length;
    int m_capacityAndFlags;
    char m_realBuf[128];

    enum {
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    inline hkStringBuf() {
        m_string = m_realBuf;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG | 128;
        m_length = 1;
        m_realBuf[0] = 0;
    }

    inline ~hkStringBuf() {
        m_length = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerTempAllocator::get().bufFree(m_string, m_capacityAndFlags & 0x3fffffff);
        }
        m_string = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

class hkTrackerTypeTreeNode;

class hkTrackerLayoutCalculator {
public:
    void calcMemberNames(
        hkTrackerTypeTreeNode const* type,
        hkArray<char, hkContainerHeapAllocator>& buffer,
        hkArray<int, hkContainerHeapAllocator>& namesOffset) throw();

protected:
    void _calcMemberNames(
        hkTrackerTypeTreeNode const* type,
        hkStringBuf& baseName,
        hkArray<char, hkContainerHeapAllocator>& buffer,
        hkArray<int, hkContainerHeapAllocator>& namesOffset) throw();
};

void hkTrackerLayoutCalculator::calcMemberNames(
    hkTrackerTypeTreeNode const* type,
    hkArray<char, hkContainerHeapAllocator>& buffer,
    hkArray<int, hkContainerHeapAllocator>& namesOffset) throw()
{
    hkStringBuf baseName;
    _calcMemberNames(type, baseName, buffer, namesOffset);
}
}   // namespace f4m_141abd8e0

// @f4 0x141abdbf0
namespace f4m_141abdbf0 {
// Havok 2014.1 hkSubString.h
struct hkSubString
{
	const char* m_start;
	const char* m_end;
};

// Havok 2014.1 hkTrackerTypeTreeNode.h
class hkTrackerTypeTreeNode
{
	public:
		enum Type
		{
			TYPE_UNKNOWN,
			TYPE_POINTER,
			TYPE_REFERENCE,
			TYPE_CLASS_TEMPLATE,
			TYPE_INT8,
			TYPE_INT16,
			TYPE_INT32,
			TYPE_INT64,
			TYPE_UINT8,
			TYPE_UINT16,
			TYPE_UINT32,
			TYPE_UINT64,
			TYPE_FLOAT32,
			TYPE_FLOAT64,
			TYPE_BOOL,
			TYPE_VOID,
			TYPE_NAMED,
			TYPE_ENUM,
			TYPE_CLASS,
			TYPE_ARRAY,
			TYPE_INT_VALUE,
			TYPE_END,
		};

		Type m_type;
		hkSubString m_name;
		int m_dimension;
		mutable const hkTrackerTypeTreeNode* m_contains;
		mutable const hkTrackerTypeTreeNode* m_next;
};

// Havok 2014.1 hkMemoryTracker.h
class hkMemoryTracker
{
	public:
		struct TypeDefinition
		{
			enum Type
			{
				TYPE_BASIC,
				TYPE_CLASS,
				TYPE_SCAN,
			};
			const char* m_typeName;
			const char* m_library;
			hkUint16 m_size;
			hkUint8 m_alignment;
			hkUint8 m_type;
		};

		const TypeDefinition* findTypeDefinition(const hkSubString& name);
		static hkMemoryTracker& __cdecl getInstance();
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerTypeLayout : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;

		struct Member
		{
			const Node* m_type;
			hkUint16 m_offset;
			hkUint16 m_size;
			const char* m_name;
			int m_flags;
		};

		const Node* m_type;
		hkArray<Member> m_members;
		hkArray<char> m_nameBuffer;
		hkUint8 m_alignment;
		hkUint16 m_size;
		hkBool m_isVirtual;
		hkBool m_fullScan;
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
struct hkTrackerLayoutTypeInfo
{
	hk_size_t m_size;
	int m_alignment;
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerLayoutCalculator : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;

		const hkTrackerTypeLayout* getLayout(const Node* node);
		hkResult calcTypeInfo(const Node* type, hkTrackerLayoutTypeInfo& typeInfo);
		static hk_size_t __cdecl calcBasicAlignment(Node::Type);
		static hk_size_t __cdecl calcBasicSize(Node::Type type);

	protected:
		const hkTrackerTypeLayout* _getLayout(const Node* type) const { return m_layoutMap.getWithDefault(type, 0); }

		hkPointerMap<const Node*, const hkTrackerTypeLayout*> m_layoutMap;
};

// src: PC_PDB_2019 0x141abdbf0
hkResult hkTrackerLayoutCalculator::calcTypeInfo(const Node* type, hkTrackerLayoutTypeInfo& typeInfo)
{
	switch (type->m_type)
	{
		case Node::TYPE_POINTER:
		case Node::TYPE_REFERENCE:
		{
			typeInfo.m_size = calcBasicSize(type->m_type);
			typeInfo.m_alignment = int(calcBasicAlignment(type->m_type));
			return HK_SUCCESS;
		}
		case Node::TYPE_ARRAY:
		{
			hkResult res = calcTypeInfo(type->m_contains, typeInfo);
			if (res == HK_FAILURE)
			{
				return HK_FAILURE;
			}
			typeInfo.m_size *= type->m_dimension;
			return HK_SUCCESS;
		}
		case Node::TYPE_NAMED:
		case Node::TYPE_CLASS:
		{
			const hkTrackerTypeLayout* layout = _getLayout(type);
			if (!layout)
			{
				hkMemoryTracker& tracker = hkMemoryTracker::getInstance();
				const hkMemoryTracker::TypeDefinition* typeDef = tracker.findTypeDefinition(type->m_name);
				if (typeDef && typeDef->m_type == hkMemoryTracker::TypeDefinition::TYPE_BASIC)
				{
					typeInfo.m_size = typeDef->m_size;
					typeInfo.m_alignment = typeDef->m_alignment;
					return HK_SUCCESS;
				}
				layout = getLayout(type);
				if (!layout)
				{
					return HK_FAILURE;
				}
			}
			typeInfo.m_size = layout->m_size;
			typeInfo.m_alignment = layout->m_alignment;
			return HK_SUCCESS;
		}
		case Node::TYPE_ENUM:
		{
			hkMemoryTracker& tracker = hkMemoryTracker::getInstance();
				const hkMemoryTracker::TypeDefinition* typeDef = tracker.findTypeDefinition(type->m_name);
			if (typeDef)
			{
				typeInfo.m_size = typeDef->m_size;
				typeInfo.m_alignment = typeDef->m_alignment;
				return HK_SUCCESS;
			}
			return HK_FAILURE;
		}
		case Node::TYPE_CLASS_TEMPLATE:
		{
			return HK_FAILURE;
		}
		default:
		{
			break;
		}
	}
	const hk_size_t size = calcBasicSize(type->m_type);
	typeInfo.m_size = size;
	typeInfo.m_alignment = int(calcBasicAlignment(type->m_type));
	if (size > 0 && typeInfo.m_alignment > 0)
	{
		return HK_SUCCESS;
	}
	return HK_FAILURE;
}
}   // namespace f4m_141abdbf0

// @f4 0x141abddb0
namespace f4m_141abddb0 {
extern uint64_t FUN_1419417d0(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_141941820(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_141ac3450(uint64_t, uint64_t);
extern uint64_t FUN_141ac3480(uint64_t, uint64_t);
extern uint64_t FUN_141ac34b0(void);

uint8_t * FUN_141abddb0(uint64_t argument1,uint8_t *argument2,uint64_t argument3,uint64_t argument4)
{
  char *value1;
  uint64_t value2;
  int64_t value3;
  uint8_t buffer18 [16];

  value1 = (char *)FUN_141941820((uint64_t)(argument3), (uint64_t)(buffer18), (uint64_t)(argument4));
  if (*value1 != '\0') {
    *argument2 = 1;
    return argument2;
  }
  value2 = FUN_141ac34b0();
  for (value3 = FUN_141ac3450((uint64_t)(value2), (uint64_t)(argument3));
      (value3 != 0 && (value3 = *(int64_t *)(value3 + 0x20), value3 != 0));
      value3 = FUN_141ac3480((uint64_t)(value2), (uint64_t)(value3))) {
    value1 = (char *)FUN_1419417d0((uint64_t)(argument4), (uint64_t)(buffer18), (uint64_t)(value3));
    if (*value1 != '\0') {
      *argument2 = 1;
      return argument2;
    }
  }
  *argument2 = 0;
  return argument2;
}
}   // namespace f4m_141abddb0
