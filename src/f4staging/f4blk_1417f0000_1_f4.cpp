// src/f4staging/f4blk_1417f0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417f1d00
namespace f4m_1417f1d00 {
// src: PC_PDB_2019 0x1417f1d00
// `anonymous namespace'::Context::Context (Havok/Common/Serialize/Tagfile/Xml/hkXmlTagfileWriter.cpp): the XML tagfile
// writer's state: an empty, null-terminated indent prefix (two spaces per level), the seen-object tracker and the options.

// src: PC_PDB_2019 (hkTagfileWriter, reduced)
class hkTagfileWriter
{
public:
    class AddDataObjectListener;
    struct Options;
};

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::SeenObjects, built by its own constructor)
    struct SeenObjects
    {
        void* m_storage[12];   // 18..78
    };
}

// `anonymous namespace'::SeenObjects::SeenObjects(hkTagfileWriter::AddDataObjectListener* listener)
void FUN_1417f1df0(SeenObjects* seen, hkTagfileWriter::AddDataObjectListener* listener);

namespace
{
    class Context
    {
    public:
        Context(hkTagfileWriter::AddDataObjectListener* listener, const hkTagfileWriter::Options& options);

        hkArray<char> m_indent;                        // 00
        int m_indentStep;                              // 10
        char m_indentChar;                             // 14
        SeenObjects m_seen;                            // 18
        const hkTagfileWriter::Options* m_options;     // 78
    };

    Context::Context(hkTagfileWriter::AddDataObjectListener* listener, const hkTagfileWriter::Options& options)
        : m_indentStep(2), m_indentChar(' ')
    {
        m_indent.pushBack(0);
        m_indent.popBack();
        FUN_1417f1df0(&m_seen, listener);
        m_options = &options;
    }
}
}   // namespace f4m_1417f1d00

// @f4 0x1417f1df0
namespace f4m_1417f1df0 {
class hkTagfileWriter
{
public:
    class AddDataObjectListener;
};

struct hkDataObject_Handle
{
    void* m_p0;
    void* m_p1;
};

struct hkDataObject;
class hkDataClass;
struct hkStringMapOperations {};

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Operations ops);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_operations;
};

struct Handle_1417f3020
{
    void* m_p0;
    void* m_p1;
};
template <typename T> struct MapOperations_1417f3020 {};

template <typename KEY, typename VAL, typename OPS>
class MapBase_1417f3020
{
public:
    MapBase_1417f3020() : m_elem(0), m_numElems(0), m_hashMod(-1) {}

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

unsigned int FUN_1417f3020(MapBase_1417f3020<Handle_1417f3020, int, MapOperations_1417f3020<Handle_1417f3020> >*, hkMemoryAllocator&, Handle_1417f3020, int);

namespace
{
    struct SeenObjects
    {
        SeenObjects(hkTagfileWriter::AddDataObjectListener* listener);

        MapBase_1417f3020<Handle_1417f3020, int, MapOperations_1417f3020<Handle_1417f3020> > m_objectIndex;
        hkArray<Handle_1417f3020, hkContainerHeapAllocator> m_handles;
        hkTagfileWriter::AddDataObjectListener* m_listener;
        hkArray<hkDataObject*, hkContainerHeapAllocator> m_objects;
        hkArray<hkDataClass*, hkContainerHeapAllocator> m_classes;
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classIndex;
    };
}

// src: PC_PDB_2019 0x1417f1df0
SeenObjects::SeenObjects(hkTagfileWriter::AddDataObjectListener* listener)
    : m_listener(listener), m_classIndex(hkStringMapOperations())
{
    Handle_1417f3020 null = { 0, 0 };
    m_handles.pushBack(null);
    FUN_1417f3020(&m_objectIndex, hkContainerHeapAllocator::s_alloc, null, 0);
}
}   // namespace f4m_1417f1df0
