// src/f4staging/f4blk_1417f0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417f0bb0
namespace f4m_1417f0bb0 {
// src: PC_PDB_2019 0x1417f0bb0

class hkDataObjectImpl;

class hkDataObject
{
public:
    hkDataObjectImpl* m_impl;
};

class hkTagfileWriter : public hkReferencedObject
{
public:
    class AddDataObjectListener : public hkReferencedObject
    {
    };

    struct Options
    {
        hkBool m_verbose;
        hkBool m_exact;
        hkBool m_writeSerializeIgnored;
        hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;
    };

    virtual hkResult save(hkDataObject const& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, Options const& options) = 0;
};

class hkXmlTagfileWriter : public hkTagfileWriter
{
public:
    virtual hkResult save(hkDataObject const& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, Options const& options);
};

namespace
{
    struct SeenObjects;
    struct Context;
}

extern "C" void FUN_1417f1df0(SeenObjects* self, hkTagfileWriter::AddDataObjectListener* userListener);
extern "C" void FUN_1417f2020(SeenObjects* self);
extern "C" void FUN_1417f3690(SeenObjects* self, hkDataObject const& obj);
extern "C" void FUN_1417f41e0(Context* self, hkDataObject const& obj, hkStreamWriter* stream);

namespace
{
    struct Indent
    {
        Indent() : m_step(2), m_char(' ')
        {
            m_buf.pushBack('\0');
            m_buf.popBack();
        }

        hkArray<char, hkContainerHeapAllocator> m_buf;
        int m_step;
        char m_char;
    };

    struct SeenObjects
    {
        SeenObjects(hkTagfileWriter::AddDataObjectListener* userListener)
        {
            FUN_1417f1df0(this, userListener);
        }
        ~SeenObjects()
        {
            FUN_1417f2020(this);
        }

        void* m_handleElem;
        int m_handleNumElems;
        int m_handleHashMod;
        void* m_pendingData;
        int m_pendingSize;
        int m_pendingCap;
        hkTagfileWriter::AddDataObjectListener* m_userListener;
        void* m_objectsData;
        int m_objectsSize;
        int m_objectsCap;
        void* m_typesData;
        int m_typesSize;
        int m_typesCap;
        void* m_nameMapElem;
        int m_nameMapNumElems;
        int m_nameMapHashMod;
        bool m_nameMapOps;
    };

    struct Context
    {
        Context(hkTagfileWriter::AddDataObjectListener* userListener, hkTagfileWriter::Options const& options)
            : m_seen(userListener)
            , m_options(&options)
        {
        }

        void writeFile(hkDataObject const& obj, hkStreamWriter* stream)
        {
            FUN_1417f41e0(this, obj, stream);
        }

        Indent m_indent;
        SeenObjects m_seen;
        hkTagfileWriter::Options const* m_options;
    };
}

hkResult hkXmlTagfileWriter::save(hkDataObject const& obj, hkStreamWriter* stream, hkTagfileWriter::AddDataObjectListener* userListener, hkTagfileWriter::Options const& options)
{
    Context context(userListener, options);
    FUN_1417f3690(&context.m_seen, obj);
    context.writeFile(obj, stream);
    stream->flush();
    return hkResult(stream->isOk() ? HK_SUCCESS : HK_FAILURE);
}
}   // namespace f4m_1417f0bb0
