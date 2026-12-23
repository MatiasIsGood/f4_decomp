// src/f4staging/f4blk_141ab0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141abd0f0
namespace f4m_141abd0f0 {
// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok (class name)
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerTempAllocator {
    hkMemoryAllocator& get(const void*) { return DAT_14382a4c8; }
};

// src: Havok (class name)
struct hkContainerHeapAllocator {
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

// src: Havok (class name)
struct hkArrayUtil {
    // src: PC_PDB_2019 0x1414d7200
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// src: Havok (class name)
template <class T>
class hkArrayBase {
public:
    // src: Havok (enum names)
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* begin() { return m_data; }
    const T& operator[](int i) const { return m_data[i]; }

    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, getCapacity() * sizeof(T));
        }
    }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        m_data[m_size++] = t;
    }

    // src: PC_PDB_2019 0x141ac04c0 (for const hkTrackerLayoutBlock*)
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() { this->_clearAndDeallocate(Allocator().get(this)); }

    void pushBack(const T& t) { this->_pushBack(Allocator().get(this), t); }
    void append(const T* a, int numElems) { this->_append(Allocator().get(this), a, numElems); }
};

// src: Havok (class name)
struct hkSubString {
    const char* m_start;
    const char* m_end;
};

// src: Havok (class name)
class hkTrackerTypeTreeNode {
public:
    // src: Havok (enum name); values: src: reasoned name
    enum Type {
        TYPE_POINTER = 1,
        TYPE_REFERENCE = 2,
        TYPE_NAMED = 3,
        TYPE_VOID = 15,
        TYPE_CLASS = 16,
        TYPE_ENUM = 17,
        TYPE_CLASS_TEMPLATE = 18,
        TYPE_ARRAY = 19
    };

    Type m_type;                              // 00
    hkSubString m_name;                       // 08
    int m_dimension;                          // 18
    const hkTrackerTypeTreeNode* m_contains;  // 20
};

// src: Havok (class name)
class hkTrackerTypeLayout {
public:
    // src: Havok (class name)
    struct Member {
        const hkTrackerTypeTreeNode* m_type;  // 00
        uint16_t m_offset;                    // 08
        uint16_t unk0A;
        uint32_t unk0C;
        uint64_t unk10;
        uint64_t unk18;
    };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    hkArray<Member> m_members;  // 18
};

// src: Havok (class name)
struct hkTrackerLayoutBlock {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    hkArray<const void*> m_references;  // 20
};

class hkTrackerLayoutCalculator;
class hkClass;
class hkStatisticsCollector;

// src: Havok (class name)
class hkTrackerLayoutHandler {
public:
    virtual ~hkTrackerLayoutHandler();
    virtual void __first_virtual_table_function__();
    virtual const hkClass* getClassType() const;
    virtual void calcContentStatistics(hkStatisticsCollector* collector, const hkClass* cls) const;
    // src: Havok (member name)
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
};

// src: Havok (class name)
class hkTrackerLayoutCalculator {
public:
    // src: PC_PDB_2019 0x141abce10
    hkTrackerLayoutHandler* getHandler(const hkSubString& name) const;
    // src: PC_PDB_2019 0x141abcf10
    const hkTrackerTypeLayout* getLayout(const hkTrackerTypeTreeNode* type);
    // src: PC_PDB_2019 0x141abd540
    size_t calcTypeSize(const hkTrackerTypeTreeNode* type);

    void getReferencesRecursive(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
};

// src: PC_PDB_2019 0x141abd0f0
void hkTrackerLayoutCalculator::getReferencesRecursive(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks)
{
    switch (curType->m_type) {
        case hkTrackerTypeTreeNode::TYPE_NAMED:
        case hkTrackerTypeTreeNode::TYPE_CLASS:
        case hkTrackerTypeTreeNode::TYPE_CLASS_TEMPLATE: {
            hkTrackerLayoutHandler* handler = getHandler(curType->m_name);
            if (handler) {
                hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator> blocks;
                handler->getReferences(curBlock, curData, curType, this, blocks);
                newBlocks.append(blocks.begin(), blocks.getSize());
                return;
            }
            if (curType->m_type == hkTrackerTypeTreeNode::TYPE_CLASS || curType->m_type == hkTrackerTypeTreeNode::TYPE_CLASS_TEMPLATE) {
                const hkTrackerTypeLayout* layout = getLayout(curType);
                if (layout) {
                    for (int i = 0; i < layout->m_members.getSize(); i++) {
                        const hkTrackerTypeLayout::Member& member = layout->m_members[i];
                        getReferencesRecursive(curBlock, static_cast<const char*>(curData) + member.m_offset, member.m_type, newBlocks);
                    }
                }
            }
            break;
        }
        case hkTrackerTypeTreeNode::TYPE_POINTER:
        case hkTrackerTypeTreeNode::TYPE_REFERENCE: {
            if (curType->m_contains->m_type == hkTrackerTypeTreeNode::TYPE_VOID) {
                break;
            }
            const void* ptr = *static_cast<void* const*>(curData);
            curBlock->m_references.pushBack(ptr);
            break;
        }
        case hkTrackerTypeTreeNode::TYPE_ARRAY: {
            int numElems = curType->m_dimension;
            curType = curType->m_contains;
            size_t elemSize = calcTypeSize(curType);
            const char* cur = static_cast<const char*>(curData);
            for (int i = 0; i < numElems; i++) {
                getReferencesRecursive(curBlock, cur, curType, newBlocks);
                cur += elemSize;
            }
            break;
        }
        default:
            break;
    }
}
}   // namespace f4m_141abd0f0

// @f4 0x141abd960
namespace f4m_141abd960 {
class hkTrackerTypeTreeNode;
class hkTrackerTypeLayout : public hkReferencedObject {
public:
  struct Member {
    const hkTrackerTypeTreeNode *m_type;
    hkUint16 m_offset, m_size;
    const char *m_name;
    int m_flags;
  };
  const hkTrackerTypeTreeNode *m_type;
  hkArray<Member> m_members;
  hkArray<char> m_nameBuffer;
  hkUint8 m_alignment;
  hkUint16 m_size;
  hkBool m_isVirtual, m_fullScan;
  hkTrackerTypeLayout(const hkTrackerTypeTreeNode *type, int alignment,
                      int size)
      : m_type(type), m_alignment(static_cast<hkUint8>(alignment)),
        m_size(static_cast<hkUint16>(size)), m_isVirtual(false),
        m_fullScan(false) {}
  virtual ~hkTrackerTypeLayout();
};
class hkTrackerLayoutCalculator : public hkReferencedObject {
public:
  typedef hkPointerMap<const hkTrackerTypeTreeNode *,
                       const hkTrackerTypeLayout *>
      LayoutMap;
  LayoutMap m_layoutMap;
  void calcMembers(const hkTrackerTypeTreeNode *, hk_size_t,
                   hkArray<hkTrackerTypeLayout::Member> &, int, int);
  void calcMemberNames(const hkTrackerTypeTreeNode *, hkArray<char> &,
                       hkArray<int> &);
  void flattenTypes();
};
// src: PC_PDB_2019 0x141abd960
void hkTrackerLayoutCalculator::flattenTypes() {
  for (LayoutMap::Iterator it = m_layoutMap.getIterator();
       m_layoutMap.isValid(it); it = m_layoutMap.getNext(it)) {
    const hkTrackerTypeLayout *layout = m_layoutMap.getValue(it);
    if (layout->m_fullScan)
      continue;
    hkTrackerTypeLayout *flat = new hkTrackerTypeLayout(
        layout->m_type, layout->m_alignment, layout->m_size);
    flat->m_isVirtual = layout->m_isVirtual;
    calcMembers(layout->m_type, layout->m_size, flat->m_members, 0, 0);
    hkInplaceArray<int, 32> namesOffset;
    calcMemberNames(layout->m_type, flat->m_nameBuffer, namesOffset);
    for (int i = 0; i < namesOffset.getSize(); ++i)
      flat->m_members[i].m_name = &flat->m_nameBuffer[namesOffset[i]];
    layout->removeReference();
    m_layoutMap.setValue(it, flat);
  }
}
}   // namespace f4m_141abd960

// @f4 0x141abde70
namespace f4m_141abde70 {
// Havok 2014.1 hkTrackerTypeTreeCache.h
class hkTrackerTypeTreeNode;
class hkTrackerTypeTreeCache : public hkReferencedObject
{
};

// Havok 2014.1 hkCachedHashMap.h
struct hkStringMapOperations {};

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Operations ops = Operations());
    ~hkCachedHashMap();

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
    hkStringMap() {}

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkStorageStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
public:
    ~hkStorageStringMap();
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
struct hkTrackerLayoutBlock;
class hkTrackerLayoutCalculator;
class hkTrackerTypeLayout;

class hkTrackerLayoutHandler : public hkReferencedObject
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks) = 0;
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc) = 0;
};

class hkTrackerLayoutCalculator : public hkReferencedObject
{
public:
    typedef hkTrackerTypeTreeNode Node;

    void addHandler(const char* name, hkTrackerLayoutHandler* handler);

    hkTrackerLayoutCalculator(hkTrackerTypeTreeCache* typeCache);
    virtual ~hkTrackerLayoutCalculator();

protected:
    hkPointerMap<const Node*, const hkTrackerTypeLayout*> m_layoutMap;
    hkPointerMap<const Node*, int> m_reportedType;
    hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;
    hkStorageStringMap<hkTrackerLayoutHandler*> m_handlers;
    hkPointerMap<const Node*, hk_size_t> m_sizeMap;
};

// Havok 2014.1 hkTrackerArrayLayoutHandler.h
class hkTrackerArrayLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerRefPtrLayoutHandler.h
class hkTrackerRefPtrLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerStringPtrLayoutHandler.h
class hkTrackerStringPtrLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerPadSpuLayoutHandler.h
class hkTrackerPadSpuLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerQueueLayoutHandler.h
class hkTrackerQueueLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerStringMapLayoutHandler.h
class hkTrackerStringMapLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerPointerMapLayoutHandler.h
class hkTrackerPointerMapLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerJobQueueLayoutHandler.h
class hkTrackerJobQueueLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerJobQueueLayoutHandler.h
class hkTrackerJobQueueDynamicDataLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerSetLayoutHandler.h
class hkTrackerSetLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerFlagsLayoutHandler.h
class hkTrackerFlagsLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerEnumLayoutHandler.h
class hkTrackerEnumLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// src: PC_PDB_2019 0x141abde70
hkTrackerLayoutCalculator::hkTrackerLayoutCalculator(hkTrackerTypeTreeCache* typeCache)
    : m_typeCache(typeCache)
{
    {
        hkTrackerLayoutHandler* handler = new hkTrackerArrayLayoutHandler;
        addHandler("hkArrayBase", handler);
        addHandler("hkArray", handler);
        addHandler("hkInplaceArray", handler);
        addHandler("hkSmallArray", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerRefPtrLayoutHandler;
        addHandler("hkRefPtr", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerStringPtrLayoutHandler;
        addHandler("hkStringPtr", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerPadSpuLayoutHandler;
        addHandler("hkPadSpu", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerQueueLayoutHandler;
        addHandler("hkQueue", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerStringMapLayoutHandler;
        addHandler("hkStringMap", handler);
        addHandler("hkStorageStringMap", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerPointerMapLayoutHandler;
        addHandler("hkPointerMap", handler);
        addHandler("hkPointerMultiMap", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerJobQueueLayoutHandler;
        addHandler("hkJobQueue", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerJobQueueDynamicDataLayoutHandler;
        addHandler("hkJobQueue::DynamicData", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerSetLayoutHandler;
        addHandler("hkSet", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerFlagsLayoutHandler;
        addHandler("hkFlags", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerEnumLayoutHandler;
        addHandler("hkEnum", handler);
        handler->removeReference();
    }
}
}   // namespace f4m_141abde70
