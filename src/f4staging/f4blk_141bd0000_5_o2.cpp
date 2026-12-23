// src/f4staging/f4blk_141bd0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <cstring>
#include <string.h>
#include <new>

// @f4 0x141bd5000
namespace f4m_141bd5000 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
};

extern void* DAT_142e1aa38[];
void FUN_141b965e0();
void FUN_141bd5060(Object*, unsigned int, unsigned __int64);

Object* FUN_141bd5000(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	FUN_141b965e0();
	apThis->pVtable = DAT_142e1aa38;
	apThis->u20 = 0;
	apThis->u18 = 0;
	FUN_141bd5060(apThis, (unsigned int)auiArg1, auiArg2);
	return apThis;
}
}   // namespace f4m_141bd5000

// @f4 0x141bd5060
namespace f4m_141bd5060 {
// src: PC_PDB_2019 0x141bd5060

extern void* NiMalloc(size_t stSizeInBytes);
extern void NiFree(void* pvMem);

class NiExtraData {
public:
    virtual ~NiExtraData();
    uint32_t m_uiRefCount;
    uint32_t unk0C;
    const char* m_kName;
};

class NiStringsExtraData : public NiExtraData {
public:
    uint32_t m_uiSize;
    char** m_ppcValue;

    void SetArray(uint32_t uiSize, const char** ppcValue);
};

void NiStringsExtraData::SetArray(uint32_t uiSize, const char** ppcValue) {
    for (uint32_t i = 0; i < m_uiSize; ++i) {
        NiFree(m_ppcValue[i]);
    }
    NiFree(m_ppcValue);

    if (ppcValue && uiSize) {
        m_uiSize = uiSize;
        m_ppcValue = (char**)NiMalloc(sizeof(char*) * uiSize);
        for (uint32_t i = 0; i < uiSize; ++i) {
            if (ppcValue[i]) {
                size_t len = strlen(ppcValue[i]) + 1;
                m_ppcValue[i] = (char*)NiMalloc(len);
                strcpy_s(m_ppcValue[i], len, ppcValue[i]);
            } else {
                m_ppcValue[i] = 0;
            }
        }
    } else {
        m_uiSize = 0;
        m_ppcValue = 0;
    }
}
}   // namespace f4m_141bd5060

// @f4 0x141bd5160
namespace f4m_141bd5160 {
void NiFree(void* memory);
void* FUN_141b3d6c0(size_t size);

struct NameTable {
    bool FUN_141bd5160(uint32_t index, const char* name);

    uint8_t unk00[0x18];
    uint32_t count;
    uint32_t unk1c;
    char** names;
};

// Replaces the name at index with a copy of name.
bool NameTable::FUN_141bd5160(uint32_t index, const char* name) {
    if (index < count) {
        if (names[index]) {
            NiFree(names[index]);
            names[index] = 0;
        }
        if (name && strlen(name)) {
            size_t size = strlen(name) + 1;
            names[index] = static_cast<char*>(FUN_141b3d6c0(size));
            strcpy_s(names[index], size, name);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141bd5160

// @f4 0x141bd5250
namespace f4m_141bd5250 {
extern void* DAT_142e1aa38[];struct Object{void* vtable;void* field8;void* field10;unsigned count;void* data;void FUN_141b965e0();Object* FUN_141bd5250();};Object* Object::FUN_141bd5250(){FUN_141b965e0();vtable=DAT_142e1aa38;data=0;count=0;return this;}
}   // namespace f4m_141bd5250

// @f4 0x141bd5280
namespace f4m_141bd5280 {
// src: New Vegas reference; FO4 target uses its address-specific name.
extern int DAT_142e1aa38;
void __cdecl FUN_141b3d920(void*);
struct NiStringsExtraData
{
    void* m_vtbl;
    void* m_data;
    void* m_auiShapeKeys;
    unsigned int m_uiItemCount;
    void** m_ppData;
    void __thiscall FUN_141bd5280();
    void __thiscall FUN_141b96670();
};

void __thiscall NiStringsExtraData::FUN_141bd5280()
{
    m_vtbl = &DAT_142e1aa38;
    for (unsigned int i = 0; i < m_uiItemCount; ++i)
        FUN_141b3d920(m_ppData[i]);
    FUN_141b3d920(m_ppData);
    m_ppData = 0;
    FUN_141b96670();
}
}   // namespace f4m_141bd5280

// @f4 0x141bd52e0
namespace f4m_141bd52e0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class NiExtraData;

void FUN_141b3d920(void* memory);
void FUN_141b96670(NiExtraData* data);

// Named data attached to a scene-graph object (base of the extra-data types).
class NiExtraData
{
public:
    virtual void Slot00();

    uint8_t unk08[0x10];
};

// Extra data holding a list of strings selected by index.  src: RTTI
class NiStringsExtraData : public NiExtraData
{
public:
    // Frees every string and the list, then runs the NiExtraData teardown (FUN_141b96670).
    virtual ~NiStringsExtraData()
    {
        for (uint32_t i = 0; i < stringCount; ++i)
            FUN_141b3d920(strings[i]);
        FUN_141b3d920(strings);
        strings = 0;
        FUN_141b96670(this);
    }

    NiStringsExtraData* FUN_141bd52e0(uint32_t flags);

    uint32_t stringCount;  // 0x18
    char** strings;        // 0x20
};

// Deleting destructor.
NiStringsExtraData* NiStringsExtraData::FUN_141bd52e0(uint32_t flags)
{
    this->NiStringsExtraData::~NiStringsExtraData();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141bd52e0

// @f4 0x141bd5390
namespace f4m_141bd5390 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a568;

class NiStringsExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiStringsExtraData::GetRTTI() const
{
    return &DAT_145c0a568;
}
}   // namespace f4m_141bd5390

// @f4 0x141bd5480
namespace f4m_141bd5480 {
void* FUN_141b3d6c0(unsigned __int64 bytes);
struct StringData
{
    virtual void slot0();
    void* field08;
    void* field10;
    unsigned int count;
    char** strings;
    int selected;
    void FUN_141b963c0(StringData* destination,void* cloning);
    void FUN_141bd5480(StringData* destination,void* cloning);
};
void StringData::FUN_141bd5480(StringData* destination,void* cloning)
{
    unsigned int i;
    size_t length;
    FUN_141b963c0(destination,cloning);
    if(strings && count>0)
    {
        destination->count=count;
        if(selected>-1 && selected<static_cast<int>(count))
            destination->selected=selected;
        else destination->selected=-1;
        destination->strings=static_cast<char**>(FUN_141b3d6c0(count*sizeof(char*)));
        for(i=0;i<count;++i)
        {
            if(strings[i])
            {
                length=strlen(strings[i])+1;
                destination->strings[i]=static_cast<char*>(FUN_141b3d6c0(length));
                strcpy_s(destination->strings[i],length,strings[i]);
            }
            else destination->strings[i]=0;
        }
    }
    else
    {
        destination->strings=0;
        destination->count=0;
    }
}
}   // namespace f4m_141bd5480

// @f4 0x141bd55a0
namespace f4m_141bd55a0 {
// Reference: FNV niswitchstringextradata.cpp counted link-array load; target uses x64 virtual stream Read and position accounting.
struct BinaryStream {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual unsigned __int64 Read(void*,unsigned __int64);unsigned __int64 position;unsigned __int64 BinaryRead(void* p,unsigned __int64 bytes){unsigned __int64 read=Read(p,bytes);position+=read;return read;}};
template<class T>inline void Load(BinaryStream* stream,T* value,unsigned int n){stream->BinaryRead(value,n*sizeof(T));}
struct Stream {
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* field1d8;
void* field1e0;
void* field1e8;
void* field1f0;
void* field1f8;
void* field200;
void* field208;
void* field210;
void* field218;
void* field220;
void* field228;
void* field230;
void* field238;
void* field240;
void* field248;
void* field250;
void* field258;
void* field260;
void* field268;
void* field270;
void* field278;
void* field280;
void* field288;
void* field290;
void* field298;
void* field2a0;
void* field2a8;
void* field2b0;
void* field2b8;
void* field2c0;
void* field2c8;
void* field2d0;
void* field2d8;
void* field2e0;
void* field2e8;
void* field2f0;
void* field2f8;
void* field300;
void* field308;
void* field310;
void* field318;
void* field320;
void* field328;
void* field330;
void* field338;
void* field340;
void* field348;
void* field350;
void* field358;
void* field360;
void* field368;
void* field370;
void* field378;
void* field380;
void* field388;
void* field390;
BinaryStream* underlying;void FUN_141bb9920(void**);};
extern void* FUN_141b3d6c0(unsigned __int64);
struct Data {void* field0;void* field8;void* field10;unsigned int count;void** objects;unsigned int value;void FUN_141b96400(Stream&);void FUN_141bd55a0(Stream&);};
void Data::FUN_141bd55a0(Stream& stream){FUN_141b96400(stream);Load(stream.underlying,&count,1);if(count>0){objects=(void**)FUN_141b3d6c0(count*sizeof(void*));for(unsigned int i=0;i<count;++i)stream.FUN_141bb9920(&objects[i]);}else objects=0;Load(stream.underlying,&value,1);}
}   // namespace f4m_141bd55a0

// @f4 0x141bd5660
namespace f4m_141bd5660 {
void FUN_141b96440();

void FUN_141bd5660(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141bd5660

// @f4 0x141bd5670
namespace f4m_141bd5670 {
void FUN_141b96450();

void FUN_141bd5670(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141bd5670

// @f4 0x141bd5680
namespace f4m_141bd5680 {
struct Writer{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual size_t Write(const void*,unsigned);size_t written;};struct Stream{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void SaveLink(void*);void FUN_141bb99c0(void*);void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;void* field238;void* field240;void* field248;void* field250;void* field258;void* field260;void* field268;void* field270;void* field278;void* field280;void* field288;void* field290;void* field298;void* field2a0;void* field2a8;void* field2b0;void* field2b8;void* field2c0;void* field2c8;void* field2d0;void* field2d8;void* field2e0;void* field2e8;void* field2f0;void* field2f8;void* field300;void* field308;void* field310;void* field318;void* field320;void* field328;void* field330;void* field338;void* field340;void* field348;void* field350;void* field358;void* field360;void* field368;void* field370;void* field378;void* field380;void* field388;void* field390;void* field398;Writer* writer;};struct Object{void* vtable;void* field08;void* field10;unsigned count,field1c;void** links;unsigned count28;void FUN_141b964a0(Stream*);void FUN_141bd5680(Stream*);};void Object::FUN_141bd5680(Stream* stream){FUN_141b964a0(stream);Writer* writer=stream->writer;writer->written+=writer->Write(&count,4);for(unsigned i=0;i<count;++i)stream->FUN_141bb99c0(links[i]);writer=stream->writer;writer->written+=writer->Write(&count28,4);}
}   // namespace f4m_141bd5680

// @f4 0x141bd5720
namespace f4m_141bd5720 {
// Reference: FNV niswitchstringextradata.cpp; reference type identity unconfirmed.
struct StringData {void* field00;void* field08;void* field10;unsigned int m_uiSize;char** m_ppcStrings;int m_iType;bool FUN_141bd5720(StringData*);};
bool StringData::FUN_141bd5720(StringData* pkOther)

{

    if (!pkOther)

        return false;

    if (m_uiSize != pkOther->m_uiSize)

        return false;

    if (m_iType != pkOther->m_iType)

        return false;

    if ((m_ppcStrings && !pkOther->m_ppcStrings) || (!m_ppcStrings && pkOther->m_ppcStrings))

        return false;

    if (m_ppcStrings)

    {

        for (unsigned int i = 0; i < m_uiSize; i++)

        {

            if ((m_ppcStrings[i] && !pkOther->m_ppcStrings[i]) || (!m_ppcStrings[i] && pkOther->m_ppcStrings[i]))

                return false;

            if (m_ppcStrings[i] && strcmp(m_ppcStrings[i], pkOther->m_ppcStrings[i]) != 0)

                return false;

        }

    }

    return true;

}
}   // namespace f4m_141bd5720

// @f4 0x141bd5810
namespace f4m_141bd5810 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

class NiSwitchStringExtraData;

void FUN_141b965e0(NiSwitchStringExtraData* data) throw(); // base class constructor (NiExtraData)

// src: RTTI
class NiSwitchStringExtraData
{
public:
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable and members.
    NiSwitchStringExtraData()
    {
        strings = NULL;
        count = 0;
        index = -1;
    }
    virtual void unk00();

    uint8_t  unk08[0x10];
    uint32_t count;   // 0x18
    uint32_t unk1C;
    void*    strings; // 0x20
    int32_t  index;   // 0x28
    uint32_t unk2C;
};

// Creates an empty switch string extra data in memory context 0x3C.
NiSwitchStringExtraData* FUN_141bd5810()
{
    MemoryContextScope scope(0x3C);
    NiSwitchStringExtraData* data =
        static_cast<NiSwitchStringExtraData*>(FUN_141b0efd0(&MemoryManager::GetSingleton(), sizeof(NiSwitchStringExtraData), 0, false));
    if (data)
    {
        FUN_141b965e0(data);
        data->NiSwitchStringExtraData::NiSwitchStringExtraData();
        return data;
    }
    return NULL;
}
}   // namespace f4m_141bd5810

// @f4 0x141bd58e0
namespace f4m_141bd58e0 {
class NiExtraData_FUN_141b965e0 {
public:
    NiExtraData_FUN_141b965e0() throw();
    virtual ~NiExtraData_FUN_141b965e0();
    char pad[0x18];
};

class NiSwitchStringExtraData : public NiExtraData_FUN_141b965e0 {
public:
    NiSwitchStringExtraData(uint32_t count, char** strings, uint32_t flag) throw();
    virtual ~NiSwitchStringExtraData();
    void FUN_141bd5950(uint32_t count, char** strings, uint32_t flag) throw();

    char** stringArray;     // 0x20
};

NiSwitchStringExtraData::NiSwitchStringExtraData(uint32_t count, char** strings, uint32_t flag) throw()
{
    stringArray = 0;
    FUN_141bd5950(count, strings, flag);
}
}   // namespace f4m_141bd58e0

// @f4 0x141bd5950
namespace f4m_141bd5950 {
// src: PC_PDB_2019 0x141bd5950

void* NiMalloc(size_t stSizeInBytes);
void NiFree(void* pvMem);

class NiSwitchStringExtraData {
public:
    uint64_t f00[3];      // +0x00..+0x17
    unsigned int m_uiSize; // +0x18
    uint32_t pad1C;        // +0x1C
    char** m_ppcData;      // +0x20
    int m_iIndex;          // +0x28

    void SetValue(unsigned int uiSize, const char** ppcData, int iIndex);
};

// src: PC_PDB_2019 0x141bd5950
void NiSwitchStringExtraData::SetValue(unsigned int uiSize, const char** ppcData, int iIndex)
{
    for (unsigned int i = 0; i < m_uiSize; ++i) {
        NiFree(m_ppcData[i]);
    }
    NiFree(m_ppcData);

    if (ppcData && uiSize) {
        m_uiSize = uiSize;
        if (iIndex > -1 && iIndex < static_cast<int>(uiSize)) {
            m_iIndex = iIndex;
        } else {
            m_iIndex = -1;
        }
        m_ppcData = static_cast<char**>(NiMalloc(sizeof(char*) * uiSize));
        for (unsigned int i = 0; i < uiSize; ++i) {
            if (ppcData[i]) {
                size_t stLen = strlen(ppcData[i]) + 1;
                m_ppcData[i] = static_cast<char*>(NiMalloc(stLen));
                strcpy_s(m_ppcData[i], stLen, ppcData[i]);
            } else {
                m_ppcData[i] = 0;
            }
        }
    } else {
        m_uiSize = 0;
        m_ppcData = 0;
        m_iIndex = -1;
    }
}
}   // namespace f4m_141bd5950

// @f4 0x141bd5a80
namespace f4m_141bd5a80 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned int u28;
};
extern void* DAT_142e1aba8[];
void FUN_141b965e0(Object* apThis);

Object* FUN_141bd5a80(Object* apThis)
{
	FUN_141b965e0(apThis);
	apThis->pVtable = DAT_142e1aba8;
	apThis->u28 = 0xffffffff;
	apThis->u20 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141bd5a80

// @f4 0x141bd5ac0
namespace f4m_141bd5ac0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
extern int DAT_142e1aba8;
void __cdecl FUN_141b3d920(void*);
struct NiStringsExtraData
{
    void* m_vtbl;
    void* m_data;
    void* m_auiShapeKeys;
    unsigned int m_uiItemCount;
    void** m_ppData;
    void __thiscall FUN_141bd5ac0();
    void __thiscall FUN_141b96670();
};

void __thiscall NiStringsExtraData::FUN_141bd5ac0()
{
    m_vtbl = &DAT_142e1aba8;
    for (unsigned int i = 0; i < m_uiItemCount; ++i)
        FUN_141b3d920(m_ppData[i]);
    FUN_141b3d920(m_ppData);
    m_ppData = 0;
    FUN_141b96670();
}
}   // namespace f4m_141bd5ac0

// @f4 0x141bd5b20
namespace f4m_141bd5b20 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class NiExtraData;

void FUN_141b3d920(void* memory);
void FUN_141b96670(NiExtraData* data);

// Named data attached to a scene-graph object (base of the extra-data types).
class NiExtraData
{
public:
    virtual void Slot00();

    uint8_t unk08[0x10];
};

// Extra data holding a list of strings selected by index.  src: RTTI
class NiSwitchStringExtraData : public NiExtraData
{
public:
    // Frees every string and the list, then runs the NiExtraData teardown (FUN_141b96670).
    virtual ~NiSwitchStringExtraData()
    {
        for (uint32_t i = 0; i < stringCount; ++i)
            FUN_141b3d920(strings[i]);
        FUN_141b3d920(strings);
        strings = 0;
        FUN_141b96670(this);
    }

    NiSwitchStringExtraData* FUN_141bd5b20(uint32_t flags);

    uint32_t stringCount;  // 0x18
    char** strings;        // 0x20
};

// Deleting destructor.
NiSwitchStringExtraData* NiSwitchStringExtraData::FUN_141bd5b20(uint32_t flags)
{
    this->NiSwitchStringExtraData::~NiSwitchStringExtraData();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141bd5b20

// @f4 0x141bd5bd0
namespace f4m_141bd5bd0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a578;

class NiSwitchStringExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSwitchStringExtraData::GetRTTI() const
{
    return &DAT_145c0a578;
}
}   // namespace f4m_141bd5bd0

// @f4 0x141bd5be0
namespace f4m_141bd5be0 {
class NiStream;

struct NiReader
{
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Advance(uint64_t size);  // vtable +0x10
    virtual void Dummy3();
    virtual void Dummy4();
    virtual uint64_t Read(void* buffer, uint64_t size);  // vtable +0x28

    uint64_t position;  // 8
};

class NiStream
{
public:
    char pad00[0x398];
    NiReader* reader;  // 398
};

class NiTriBasedGeomData
{
public:
    virtual ~NiTriBasedGeomData();
    virtual void LoadBinary(NiStream& stream);
};

extern "C" void* FUN_141b3d6c0(uint64_t size);

class NiTriShapeData : public NiTriBasedGeomData
{
public:
    // src: PC_PDB_2019 0x141bd5be0
    void LoadBinary(NiStream& stream);

    char pad08[0x80 - 0x08];
    uint32_t vertexCount;  // 80
    void* vertices;  // 88
};

void NiTriShapeData::LoadBinary(NiStream& stream)
{
    NiTriBasedGeomData::LoadBinary(stream);

    NiReader* reader = stream.reader;
    reader->position += reader->Read(&vertexCount, 4);

    uint8_t hasVertices;
    reader = stream.reader;
    reader->position += reader->Read(&hasVertices, 1);

    if (hasVertices && vertexCount)
    {
        void* buffer = FUN_141b3d6c0((uint64_t)vertexCount * 2);
        vertices = buffer;
        reader = stream.reader;
        reader->position += reader->Read(buffer, (uint64_t)vertexCount * 2);
    }

    uint16_t num;
    reader = stream.reader;
    reader->position += reader->Read(&num, 2);

    if (num)
    {
        for (uint16_t i = 0; i < num; ++i)
        {
            NiReader* r = stream.reader;
            uint16_t value;
            r->position += r->Read(&value, 2);
            if (value)
            {
                NiReader* r2 = stream.reader;
                uint64_t size = (uint64_t)value * 2;
                r2->Advance(size);
            }
        }
    }
}
}   // namespace f4m_141bd5be0

// @f4 0x141bd5d10
namespace f4m_141bd5d10 {
void FUN_141bdb030();

void FUN_141bd5d10(void)
{
    FUN_141bdb030();
    return;
}
}   // namespace f4m_141bd5d10

// @f4 0x141bd5d20
namespace f4m_141bd5d20 {
void FUN_141bdb040();

void FUN_141bd5d20(void)
{
    FUN_141bdb040();
    return;
}
}   // namespace f4m_141bd5d20

// @f4 0x141bd5d30
namespace f4m_141bd5d30 {
struct BinaryOutput {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    void Write(const void* data, size_t size) {
        position += DoWrite(data, size);
    }
};

class NiStream {
public:
    uint8_t unknown00[0x3a0];
    BinaryOutput* output;
};

class NiTriBasedGeomData {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void SaveBinary(NiStream& kStream);
    uint8_t pad08[0x80 - 8];
};

class NiTriShapeData : public NiTriBasedGeomData {
public:
    virtual void SaveBinary(NiStream& kStream);

    uint32_t m_uiTriListLength;     // 0x80
    uint32_t pad84;
    uint16_t* m_pusTriList;         // 0x88
};

// src: PC_PDB_2019 0x141bd5d30
void NiTriShapeData::SaveBinary(NiStream& kStream)
{
    NiTriBasedGeomData::SaveBinary(kStream);
    kStream.output->Write(&m_uiTriListLength, 4);
    bool bHasList = m_pusTriList != 0;
    kStream.output->Write(&bHasList, 1);
    if (bHasList)
    {
        uint16_t* list = m_pusTriList;
        uint32_t len = m_uiTriListLength;
        kStream.output->Write(list, len * 2);
    }
    unsigned short usnormals = 0;
    kStream.output->Write(&usnormals, 2);
}
}   // namespace f4m_141bd5d30

// @f4 0x141bd5e00
namespace f4m_141bd5e00 {
extern "C" int memcmp(const void*, const void*, size_t);

class NiTriShapeData
{
public:
    bool FUN_141bd5e00(NiTriShapeData* other);
    bool FUN_141bdb0a0(NiTriShapeData* other);

    char pad00[0x80];
    uint32_t triangleCount;     // 0x80
    uint16_t* triangles;        // 0x88
};

bool NiTriShapeData::FUN_141bd5e00(NiTriShapeData* other)
{
    if (!FUN_141bdb0a0(other))
        return false;
    if (triangleCount != other->triangleCount)
        return false;
    return memcmp(triangles, other->triangles, triangleCount * 2) == 0;
}
}   // namespace f4m_141bd5e00

// @f4 0x141bd5f40
namespace f4m_141bd5f40 {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       TPtrAllocation<NiPoint3> pkVertex,
                       TPtrAllocation<NiPoint3> pkNormal,
                       TPtrAllocation<NiColorA> pkColor,
                       TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usNumTextureSets,
                       DataFlags eNBTMethod,
                       unsigned short usTriangles);

public:
    virtual ~NiTriBasedGeomData();

    unsigned short m_usTriangles;
    unsigned short m_usActiveTriangles;
};

class NiTriShapeData : public NiTriBasedGeomData
{
public:
    NiTriShapeData(unsigned short usVertices,
                   TPtrAllocation<NiPoint3> pkVertex,
                   TPtrAllocation<NiPoint3> pkNormal,
                   TPtrAllocation<NiColorA> pkColor,
                   TPtrAllocation<NiPoint2> pkTexture,
                   DataFlags eNBTMethod,
                   unsigned int auiTriangles,
                   unsigned short* pusTriList);
    virtual ~NiTriShapeData();

    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};

// src: PC_PDB_2019 0x141bd5f40
NiTriShapeData::NiTriShapeData(unsigned short usVertices,
                               TPtrAllocation<NiPoint3> pkVertex,
                               TPtrAllocation<NiPoint3> pkNormal,
                               TPtrAllocation<NiColorA> pkColor,
                               TPtrAllocation<NiPoint2> pkTexture,
                               DataFlags eNBTMethod,
                               unsigned int auiTriangles,
                               unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor, pkTexture, pkTexture.m_pkData ? 1 : 0, eNBTMethod,
                         (unsigned short)auiTriangles)
{
    m_uiTriListLength = 3 * auiTriangles;
    m_pusTriList = pusTriList;
}
}   // namespace f4m_141bd5f40

// @f4 0x141bd5fd0
namespace f4m_141bd5fd0 {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       TPtrAllocation<NiPoint3> pkVertex,
                       TPtrAllocation<NiPoint3> pkNormal,
                       TPtrAllocation<NiColorA> pkColor,
                       TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usNumTextureSets,
                       DataFlags eNBTMethod,
                       unsigned short usTriangles);

public:
    virtual ~NiTriBasedGeomData();

    unsigned short m_usTriangles;
    unsigned short m_usActiveTriangles;
};

class NiTriShapeData : public NiTriBasedGeomData
{
public:
    NiTriShapeData(unsigned short usVertices,
                   TPtrAllocation<NiPoint3> pkVertex,
                   TPtrAllocation<NiColorA> pkColor,
                   TPtrAllocation<NiPoint2> pkTexture,
                   unsigned int auiTriangles,
                   unsigned short* pusTriList);
    virtual ~NiTriShapeData();

    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};

// src: PC_PDB_2019 0x141bd5fd0
NiTriShapeData::NiTriShapeData(unsigned short usVertices,
                               TPtrAllocation<NiPoint3> pkVertex,
                               TPtrAllocation<NiColorA> pkColor,
                               TPtrAllocation<NiPoint2> pkTexture,
                               unsigned int auiTriangles,
                               unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, 0, pkColor, pkTexture, pkTexture.m_pkData ? 1 : 0, NBT_METHOD_NONE,
                         (unsigned short)auiTriangles)
{
    m_uiTriListLength = 3 * auiTriangles;
    m_pusTriList = pusTriList;
}
}   // namespace f4m_141bd5fd0
