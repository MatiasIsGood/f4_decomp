// src/f4staging/f4blk_1426e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x1426e46e0
namespace f4m_1426e46e0 {
struct FUN_1426e46e0_Object;
const char* FUN_141b41fe0(FUN_1426e46e0_Object* object);

// Reasoned: the buffer size needed for the object's name (length plus two).
int32_t FUN_1426e46e0(FUN_1426e46e0_Object* object)
{
    return (int32_t)strlen(FUN_141b41fe0(object)) + 2;
}
}   // namespace f4m_1426e46e0

// @f4 0x1426e48a0
namespace f4m_1426e48a0 {
struct String_1426e48a0
{
    const char* data;                         
};

struct BindInterface_1426e48a0
{
    uint64_t unk00;                           
    uint64_t unk08;                           
    uint16_t* buffer;                         
};

struct Object_1426e48a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint32_t unk28(uint32_t size, void* data);

    void* pVM;                                
    BindInterface_1426e48a0* pBindInterface;  
    uint8_t lockOwner;                        
};

extern "C" const char* FUN_141b41fe0(String_1426e48a0* str);
extern "C" uint32_t FUN_140466520(Object_1426e48a0* object, uint64_t size);


// src: PC_PDB_2019 0x1426e48a0
bool FUN_1426e48a0(Object_1426e48a0* object, String_1426e48a0* arkStorage)
{
    const char* text = FUN_141b41fe0(arkStorage);
    size_t rawLength = strlen(text);
    uint16_t shortLength = (uint16_t)rawLength;
    uint16_t outParam = shortLength;

    uint32_t result;
    if (object->lockOwner != 0 && object->pBindInterface != 0)
    {
        result = FUN_140466520(object, 2);
        if (result == 0)
        {
            uint16_t value = outParam;
            BindInterface_1426e48a0* iface = object->pBindInterface;
            uint16_t* destination = iface->buffer;
            destination[0] = value;
            (&iface->buffer)[0] += 1;
        }
    }
    else
    {
        result = object->unk28(2, &outParam);
    }

    bool succeeded = (result == 0);
    if (succeeded && shortLength != 0)
    {
        const char* textAgain = FUN_141b41fe0(arkStorage);
        return object->unk28(shortLength, (void *)(textAgain)) == 0;
    }
    return succeeded;
}
}   // namespace f4m_1426e48a0

// @f4 0x1426e4a30
namespace f4m_1426e4a30 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

// One keyed entry of a record: key at 0x00, value at 0x08.
struct RecordEntry
{
    uint64_t key;
    uint8_t value[0x18];  // 0x08
};

// Named record with a packed entry count (count in bits 3 and up).
struct Record
{
    void* unk00;
    FixedString name;     // 0x08
    uint32_t countBits;   // 0x10
    uint32_t pad14;
    RecordEntry entries[1];  // 0x18
};

extern uint32_t DAT_1458d4178;
extern FixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

void FUN_141b41d40(FixedString* string, const char* text);
const char* FUN_141b41fe0(const FixedString* string);
int FUN_142936bcc(void (*function)());
void DAT_142b57d10();
struct SizeCounter
{
    uint32_t size;
};

uint32_t FUN_1426e62d0(SizeCounter* counter, const uint64_t* key, const uint8_t* value);

// Number of bytes the record takes when written out; a missing record writes an empty name.
uint32_t FUN_1426e4a30(const Record* record)
{
    if (record)
    {
        uint32_t nameSize = static_cast<uint32_t>(strlen(FUN_141b41fe0(&record->name))) + 5;
        SizeCounter counter;
        counter.size = 0;
        uint32_t count = record->countBits >> 3;
        for (uint32_t i = 0; i < count; ++i)
        {
            const RecordEntry& entry = record->entries[i];
            counter.size += FUN_1426e62d0(&counter, &entry.key, entry.value);
        }
        return counter.size + nameSize;
    }
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    return static_cast<uint32_t>(strlen(FUN_141b41fe0(&DAT_1458d4170))) + 2;
}
}   // namespace f4m_1426e4a30

// @f4 0x1426e4e10
namespace f4m_1426e4e10 {
class BSFixedString {
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    const char* pData;
};

namespace BSStorageDefs {
enum ErrorCode {
    kNone = 0,
    kFailed = 1
};
}

class BSStorage {
public:
    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern "C" int __cdecl atexit(void(__cdecl*)(void));
void __cdecl DAT_142b57d10();

namespace BSScript {

struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
};

class BoundScript {
public:
    enum DiffType {
        kNone = 0,
        kAdded = 1,
        kChanged = 2
    };

    class SimpleValue {
    public:
        char m_data[24];
    };

    struct Property {
        BSFixedString name;
        SimpleValue value;
    };

    long iRefCount;
    BSFixedString sType;
    DiffType eDiffType : 3;
    unsigned int uiPropertyCount : 29;
    Property kProperties[1];
};

class ObjectBindPolicy {
protected:
    static bool WriteString(BSStorage& arkStorage, const BSFixedString& asString);
    static bool WriteBoundInfo(BSStorage& arkStorage, const IHandleReaderWriter& akHandleReaderWriter,
                               const BoundScript* akBoundInfo);

private:
    static bool WritePropertyValue(BSStorage& arkStorage, const IHandleReaderWriter& akHandleReaderWriter,
                                   const BSFixedString& asName, const BoundScript::SimpleValue& akValue);
};

// src: PC_PDB_2019 0x1426e4e10
bool ObjectBindPolicy::WriteBoundInfo(BSStorage& arkStorage, const IHandleReaderWriter& akHandleReaderWriter,
                                      const BoundScript* akBoundInfo)
{
    if (akBoundInfo) {
        if (WriteString(arkStorage, akBoundInfo->sType) &&
            arkStorage.Write<unsigned char>((unsigned char)akBoundInfo->eDiffType) == BSStorageDefs::kNone &&
            arkStorage.Write<unsigned short>((unsigned short)akBoundInfo->uiPropertyCount) == BSStorageDefs::kNone) {
            unsigned int uiCount = akBoundInfo->uiPropertyCount;
            bool bSuccess = true;
            int iContinue = 1;
            for (unsigned int i = 0; i < uiCount && iContinue == 1; i++) {
                const BoundScript::Property& kProperty = akBoundInfo->kProperties[i];
                bSuccess = bSuccess && WritePropertyValue(arkStorage, akHandleReaderWriter, kProperty.name, kProperty.value);
                iContinue = bSuccess != 0;
            }
            return bSuccess;
        }
        return false;
    }
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(DAT_142b57d10);
    }
    return WriteString(arkStorage, DAT_1458d4170);
}

}  // namespace BSScript
}   // namespace f4m_1426e4e10
