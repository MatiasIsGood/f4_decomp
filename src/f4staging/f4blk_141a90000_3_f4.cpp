// src/f4staging/f4blk_141a90000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a939a0
namespace f4m_141a939a0 {
class hkContainerHeapAllocator;
class hkCriticalSection;
class hkDisplayGeometry;
class hkIArchive;
class hkProcessHandler;

class hkBool
{
public:
    hkBool() : m_bool(false) {}
    hkBool(bool value) : m_bool(value) {}
    hkBool& operator=(bool value) { m_bool = value; return *this; }
    operator bool() const { return m_bool; }
private:
    bool m_bool;
};

template <typename T, typename A>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacity;
};

template <typename K, typename V, typename A>
class hkPointerMap
{
public:
    void* m_keys;
    int m_size;
    int m_capacity;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
protected:
    int m_referenceCount;
};

class hkDebugDisplayHandler
{
public:
    virtual void addGeometry();
};

class hkProcess
{
public:
    virtual void consumeCommand(unsigned char command);
protected:
    hkBool m_isOk;
    hkIArchive* m_inputStream;
    hkIArchive* m_outputStream;
    hkProcessHandler* m_processHandler;
    int m_processId;
};

class hkStringPtr
{
public:
    hkStringPtr();
    ~hkStringPtr();
private:
    void* m_string;
};

class hkIArchive
{
public:
    void readArrayGeneric(void* array, int elementCount, int elementSize);
};

void FUN_141a959f0(hkIArchive* archive, unsigned __int64* value);

class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    // src: PC_PDB_2019 0x141a939a0
    virtual void consumeCommand(unsigned char command);
protected:
    void processGeometryWithHashRequested(const unsigned __int64& hash);
    void processGeometryWithHashNotRequested(const unsigned __int64& hash);
private:
    hkCriticalSection* m_outstreamLock;
    hkArray<hkDisplayGeometry*, hkContainerHeapAllocator> m_geometriesAwaitingRequests;
    hkArray<hkDisplayGeometry*, hkContainerHeapAllocator> m_geometriesAwaitingDeparture;
    hkReferencedObject* m_continueData;
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_hashCountMap;
    int m_simpleShapesPerPart;
    int m_simpleShapesPerFrame;
    hkBool m_sendHashes;
};

void hkServerDebugDisplayHandler::consumeCommand(unsigned char command)
{
    switch (command)
    {
    case '2':
        {
            hkStringPtr compilerString;
            unsigned int hash;
            m_inputStream->readArrayGeneric(&hash, 4, 1);
            m_simpleShapesPerPart = hash;
            m_inputStream->readArrayGeneric(&hash, 1, 1);
            m_sendHashes = *((unsigned char*)&hash) != 0;
            m_inputStream->readArrayGeneric(&hash, 4, 1);
            m_simpleShapesPerFrame = hash;
        }
        break;
    case '1':
        {
            unsigned __int64 hash;
            FUN_141a959f0(m_inputStream, &hash);
            processGeometryWithHashNotRequested(hash);
        }
        break;
    case '0':
        {
            unsigned __int64 hash;
            FUN_141a959f0(m_inputStream, &hash);
            processGeometryWithHashRequested(hash);
        }
        break;
    }
}
}   // namespace f4m_141a939a0

// @f4 0x141a93e90
namespace f4m_141a93e90 {
class hkTransformf;

class hkDisplayGeometry : public hkReferencedObject {
public:
    hkUint8 m_pad[0x50];
    int m_type;
    // Wait: m_geometry is at +0x10! Let's check: hkReferencedObject is 0x10 bytes!
};

struct hkDisplayGeometryEx : public hkReferencedObject {
    void* m_geometry; // +0x10
    hkUint8 m_pad[0x48];
    int m_type;       // +0x60
};

class hkDisplayGeometryBuilder {
public:
    virtual ~hkDisplayGeometryBuilder() {}
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual hkBool buildPartialDisplayGeometries(const void* source, int& numGeoms, void* continueData, hkArray<hkDisplayGeometry*>& geoms) const = 0; // +0x28
    virtual void* getInitialContinueData(const void* source) const = 0; // +0x30
};

class hkServerDebugDisplayHandler {
public:
    hkUint8 m_pad[0x88];
    int m_maxGeomsPerPacket;

protected:
    hkResult addGeometryPart(const hkArrayBase<hkDisplayGeometry*>& geoms, const hkTransformf& transform, unsigned long long id, int tag, unsigned long long shapeIdHint, hkBool isLastPart);

public:
    hkResult addGeometryFromBuilder(const void* source, const hkDisplayGeometryBuilder* builder, const hkTransformf& transform, unsigned long long id, int tag, unsigned long long shapeIdHint);
};

hkResult hkServerDebugDisplayHandler::addGeometryFromBuilder(
    const void* source,
    const hkDisplayGeometryBuilder* builder,
    const hkTransformf& transform,
    unsigned long long id,
    int tag,
    unsigned long long shapeIdHint)
{
    void* continueData = builder->getInitialContinueData(source);
    bool ok = true;
    hkArray<hkDisplayGeometry*> geoms;
    hkBool done;
    do {
        int maxGeoms = m_maxGeomsPerPacket;
        done = builder->buildPartialDisplayGeometries(source, maxGeoms, continueData, geoms);
        for (int i = geoms.getSize() - 1; i >= 0; --i) {
            hkDisplayGeometryEx* g = (hkDisplayGeometryEx*)geoms[i];
            if (g->m_type == 6 && g->m_geometry == 0) {
                {
                    char buf[512];
                    hkErrStream os(buf, 512);
                    os << "Unable to build display geometry from source";
                    hkError::messageReport(-1, buf, "hkServerDebugDisplayHandler.cpp", 0x41f);
                }
                geoms.removeAt(i);
            }
        }
        if (geoms.getSize() != 0) {
            ok = (addGeometryPart(geoms, transform, id, tag, shapeIdHint, done) == HK_SUCCESS);
        }
        if (!ok) {
            break;
        }
        hkReferencedObject::removeReferences((const hkReferencedObject* const*)geoms.begin(), geoms.getSize(), sizeof(hkDisplayGeometry*));
        geoms.clear();
    } while (!done);

    hkResult res;
    res.m_enum = ok ? HK_SUCCESS : HK_FAILURE;
    return res;
}
}   // namespace f4m_141a93e90
