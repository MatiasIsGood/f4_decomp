// src/f4staging/f4blk_1417e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ee5e0
namespace f4m_1417ee5e0 {
struct Reader;
struct Object2;
struct Object3;

struct Reader
{
    uint8_t pad0[0xb0];
    int mb0;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    int m0;
};

extern "C" void* FUN_141941fd0(Reader*, void*) throw();
extern "C" Object2* FUN_1419417d0(void*, void*, void*) throw();
extern "C" void* FUN_1417ed800(Reader*) throw();
extern "C" void* FUN_141941f10(Reader*) throw();
extern "C" int FUN_1417edaf0(Reader*) throw();
extern "C" void* FUN_141942230(Reader*, void*) throw();
extern "C" void* FUN_141942780(void*, void*, void*) throw();
extern "C" void* FUN_1417ed870(Reader*, Object3*) throw();

void* FUN_1417ee5e0(Reader* apThis, Object3* blockName, void* valueOut, void* apArg1)
{
    unsigned char tmp[24];
    char tmp2;
    int res;
    if (apThis->mb0 == 1)
    {
        void* result = FUN_141941fd0(apThis, tmp);
        Object2* result2 = FUN_1419417d0(result, &tmp2, valueOut);
        if (result2->m0 != 0)
        {
            FUN_1417ed800(apThis);
            FUN_141941f10(apThis);
            int result5 = FUN_1417edaf0(apThis);
            if (result5 == 4)
            {
                void* result6 = FUN_141942230(apThis, tmp);
                FUN_141942780(&res, result6, apArg1);
                if (res != 0)
                {
                    blockName->m0 = res;
                    return blockName;
                }
                FUN_141941f10(apThis);
                FUN_1417ed870(apThis, blockName);
                return blockName;
            }
        }
    }
    blockName->m0 = 1;
    return blockName;
}
}   // namespace f4m_1417ee5e0

// @f4 0x1417ee6b0
namespace f4m_1417ee6b0 {
struct hkSubString
{
    const char* m_start;
    const char* m_end;
    class hkBool operator==(const char* s) const;
};

class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkResult
{
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(Enum e) : m_enum(e) {}
    bool operator==(Enum e) const { return m_enum == e; }
    bool operator!=(Enum e) const { return m_enum != e; }
    Enum m_enum;
};

class hkXmlStreamParser
{
public:
    enum Token { TOKEN_NONE = 0, TOKEN_BLOCK_START = 1, TOKEN_TEXT = 4 };
    Token advance();
    hkSubString getBlockName() const;
    hkSubString getLexeme() const;
    static hkResult parseReal(const hkSubString& s, float& out);

    char pad00[0xb0];
    Token m_token;              // 0xb0
};

namespace {

class Reader : public hkXmlStreamParser
{
public:
    hkResult _parseReal(const char* blockName, float& valueOut);
    void FUN_1417ed800();                       // _pushBlock
    hkResult FUN_1417ed870();                   // _popBlock
    Token FUN_1417edaf0();                      // _skipWhiteSpace
};

// src: PC_PDB_2019 0x1417ee6b0
hkResult Reader::_parseReal(const char* blockName, float& valueOut)
{
    if (m_token != TOKEN_BLOCK_START || !(getBlockName() == blockName))
        return hkResult::HK_FAILURE;
    FUN_1417ed800();
    advance();
    if (FUN_1417edaf0() != TOKEN_TEXT)
        return hkResult::HK_FAILURE;
    hkResult res = parseReal(getLexeme(), valueOut);
    if (res != hkResult::HK_SUCCESS)
        return res;
    advance();
    return FUN_1417ed870();
}

}
}   // namespace f4m_1417ee6b0

// @f4 0x1417eeb40
namespace f4m_1417eeb40 {
struct Scratch_1417eeb40
{
    uint64_t unk00;             
    uint64_t unk08;             
};

void FUN_1417ed800(void* object);
void FUN_141941f10(void* object);
int FUN_1417edaf0(void* object);
void FUN_141942230(void* object, uint64_t* value);
void FUN_141942860(int* result, uint64_t* value, uint64_t* input);
void FUN_1417ed870(void* object, int* result);

int* FUN_1417eeb40(void* object, int* result, int* values, int count)
{
    FUN_1417ed800(object);
    FUN_141941f10(object);

    for (int index = 0; index < count; ++index)
    {
        if (FUN_1417edaf0(object) != 4)
        {
            *result = 1;
            return result;
        }

        Scratch_1417eeb40 scratch;
        FUN_141942230(object, (uint64_t*)&scratch);

        int status;
        FUN_141942860(&status, (uint64_t*)&scratch, (uint64_t*)&values[index]);
        if (status != 0)
        {
            *result = status;
            return result;
        }

        FUN_141941f10(object);
    }

    FUN_1417ed870(object, result);
    return result;
}
}   // namespace f4m_1417eeb40

// @f4 0x1417eeee0
namespace f4m_1417eeee0 {
// src: reasoned names for the two reference counts and their operations
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw();

    void addReference() const
    {
        ++m_refCount;
    }

    void removeReference() const throw()
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    void addExternalReference() const
    {
        ++m_externalCount;
        addReference();
    }

    void removeExternalReference() const throw()
    {
        --m_externalCount;
        removeReference();
    }

private:
    mutable uint16_t m_externalCount;
    mutable int m_refCount;
};

// src: PC_PDB_2019 0x1417eeee0
class hkDataClassImpl : public hkDataRefCounted
{
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

// src: reasoned name for the class implementation handle
class hkDataClass
{
public:
    explicit hkDataClass(const hkDataClassImpl* impl) : m_impl(impl) {}

private:
    const hkDataClassImpl* m_impl;
};

// src: PC_PDB_2019 0x1417eeee0
class hkDataObject
{
public:
    explicit hkDataObject(hkDataObjectImpl* impl) : m_impl(impl) {}

    hkDataObjectImpl* m_impl;
};

// src: reasoned name for the local external reference held while parsing
class ScopedObjectReference
{
public:
    explicit ScopedObjectReference(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl) {
            m_impl->addExternalReference();
        }
    }

    ~ScopedObjectReference() throw()
    {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }

private:
    hkDataObjectImpl* m_impl;
};

class hkTypeManager;

// src: reasoned declarations from the data world virtual interface
class hkDataWorld
{
public:
    virtual ~hkDataWorld();
    virtual int getType() const;
    virtual hkTypeManager& getTypeManager();
    virtual hkDataObject getContents() const;
    virtual hkDataClassImpl* newClass(const hkDataClass& klass);
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const;
    virtual void newArray();
    virtual hkDataClassImpl* copyClassFromWorld(const char* name, const hkDataWorld& world);
    virtual void findObject();
    virtual void findAllClasses();
    virtual hkDataClassImpl* findClass(const char* name) const;
};

extern const char DAT_142d13058[]; // src: STRING "type"
extern const char DAT_142d124d8[];
extern "C" const char* FUN_1417eda70(void* reader, const char* name);
extern "C" hkResult* FUN_1417ef040(void* reader, hkResult* result, const hkDataObject& obj);
extern "C" hkResult* FUN_1417ef3c0(void* reader, hkResult* result, const char* id, const hkDataObject& obj);

namespace
{
class Reader
{
public:
    hkResult _parseAndCreateObject(const hkDataClassImpl* klassImpl, hkDataObject& objOut);

private:
    // src: reasoned layout for the data world member
    uintptr_t m_unk00;
    uintptr_t m_unk08;
    uintptr_t m_unk10;
    uintptr_t m_unk18;
    uintptr_t m_unk20;
    uintptr_t m_unk28;
    uintptr_t m_unk30;
    uintptr_t m_unk38;
    uintptr_t m_unk40;
    uintptr_t m_unk48;
    uintptr_t m_unk50;
    uintptr_t m_unk58;
    uintptr_t m_unk60;
    uintptr_t m_unk68;
    uintptr_t m_unk70;
    uintptr_t m_unk78;
    uintptr_t m_unk80;
    uintptr_t m_unk88;
    uintptr_t m_unk90;
    uintptr_t m_unk98;
    uintptr_t m_unka0;
    uintptr_t m_unka8;
    uintptr_t m_unkb0;
    hkDataWorld* m_world;
};

// src: PC_PDB_2019 0x1417eeee0
hkResult Reader::_parseAndCreateObject(const hkDataClassImpl* klassImpl, hkDataObject& objOut)
{
    if (!klassImpl) {
        const char* type = FUN_1417eda70(this, DAT_142d13058);
        if (!type) {
            return HK_FAILURE;
        }
        klassImpl = m_world->findClass(type);
        if (!klassImpl) {
            return HK_FAILURE;
        }
    }

    const char* id = FUN_1417eda70(this, DAT_142d124d8);
    hkDataClass klass(klassImpl);
    hkDataObjectImpl* impl = m_world->newObject(klass, false);
    const hkDataObject obj(impl);
    ScopedObjectReference reference(impl);

    hkResult res;
    FUN_1417ef040(this, &res, obj);
    hkResult result = res;
    if (result != HK_SUCCESS) {
        return result;
    }
    if (id) {
        result = *FUN_1417ef3c0(this, &res, id, obj);
        if (result != HK_SUCCESS) {
            return result;
        }
    }

    if (impl) {
        impl->addExternalReference();
    }
    if (objOut.m_impl) {
        objOut.m_impl->removeExternalReference();
    }
    objOut.m_impl = impl;
    return HK_SUCCESS;
}
}
}   // namespace f4m_1417eeee0
