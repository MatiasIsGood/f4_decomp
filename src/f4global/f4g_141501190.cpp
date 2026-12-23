#include "hkPlanarPrelude.h"

extern "C" void FUN_1416ddfb0(int id, const char* description, const char* file, int line);

class hkClass {};

struct hkPackfilePatchNode {
    hkUint16 m_tag;
    hkUint8 m_pad[0x0e];
    bool (*m_predicate)(hkVariant v);
    hkPackfilePatchNode* m_next;
};

extern hkPackfilePatchNode* DAT_145b07080;

class hkPackfileWriter {
public:
    struct Options {
        int m_a;
        int m_b;
        hkBool m_writeMetaInfo;
        hkBool m_writeSerialized;
        const char* m_userTag;
        hkArray<hkUint16> m_tags;

        Options(const Options& o)
            : m_a(o.m_a)
            , m_b(o.m_b)
            , m_writeMetaInfo(o.m_writeMetaInfo)
            , m_writeSerialized(o.m_writeSerialized)
            , m_userTag(o.m_userTag)
        {
            m_tags.append(o.m_tags.begin(), o.m_tags.getSize());
        }
    };

    class AddObjectListener {};

    virtual ~hkPackfileWriter();
    virtual void setContents(const void* data, const hkClass& klass, AddObjectListener* listener);
    virtual hkResult save(hkStreamWriter* stream, const Options& options);
};

class hkBinaryPackfileWriter : public hkPackfileWriter {
public:
    hkUint8 m_pad[0x138];

    hkBinaryPackfileWriter(const Options& options);
    virtual ~hkBinaryPackfileWriter();
    virtual hkResult save(hkStreamWriter* stream, const Options& options);
};

struct SaveFlags {
    int m_storage;
    inline int get(int mask) const { return m_storage & mask; }
};

hkResult savePackfile(const void* object, const hkClass& klass, hkStreamWriter* writer, const hkPackfileWriter::Options& packFileOptions, hkPackfileWriter::AddObjectListener* userListener, SaveFlags flags) {
    if (writer) {
        hkPackfileWriter::Options opts(packFileOptions);
        hkVariant v;
        v.m_object = const_cast<void*>(object);
        v.m_class = &klass;
        for (hkPackfilePatchNode* node = DAT_145b07080; node != 0; node = node->m_next) {
            if (node->m_predicate(v)) {
                hkUint16 tag = node->m_tag;
                opts.m_tags.pushBack(tag);
            }
        }

        if (flags.get(2)) {
            opts.m_writeSerialized = true;
        }
        if (flags.get(1)) {
            char buf[512];
            hkErrStream err(buf, 512);
            err << "hkSerializeUtil::savePackfile will not save an Xml Packfile as this format can lose data precision, writing a binary packfile instead. Use the deprecated packfile writer if you need an Xml Packfile";
            FUN_1416ddfb0(0x1d29011f, buf, "Util\\hkSerializeUtil.cpp", 0x27b);
        }

        hkBinaryPackfileWriter pw(opts);
        pw.setContents(object, klass, userListener);
        return pw.save(writer, opts);
    }
    return HK_FAILURE;
}
