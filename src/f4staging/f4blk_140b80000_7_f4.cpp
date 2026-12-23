// src/f4staging/f4blk_140b80000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b87140
namespace f4m_140b87140 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    explicit Value(double number) : pObjectInterface(nullptr), Type(VT_Number) { Data.Number = number; }
    ~Value() {
        if ((static_cast<unsigned char>(Type >> 6) & 1) != 0)
            pObjectInterface->ObjectRelease(this, Data.Object);
    }

    bool PushBack(const Value& value) { return pObjectInterface->PushBack(Data.Object, value); }
    bool SetMember(const char* name, const Value& value) {
        return pObjectInterface->SetMember(Data.Object, name, value, (Type & 0x8f) == VT_DisplayObject);
    }

private:
    class ObjectInterface {
    public:
        bool SetMember(void* object, const char* name, const Value& value, bool displayObject);
        bool PushBack(void* object, const Value& value);
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType : unsigned int { VT_Undefined, VT_Number = 5, VT_DisplayObject = 10 };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    union {
        void* Object;
        double Number;
    } Data;
    uint64_t DataAux;
};

class Movie {
public:
    void CreateObject(Value* value, const char* className = nullptr, const Value* args = nullptr, unsigned int count = 0);
};
}
}

extern "C" void FUN_1420ff480(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value,
                             const char* className, const Scaleform::GFx::Value* args, unsigned int count);

inline void Scaleform::GFx::Movie::CreateObject(Value* value, const char* className,
                                               const Value* args, unsigned int count) {
    FUN_1420ff480(this, value, className, args, count);
}

class BSFixedString {
public:
    const char* data() const { return pData; }
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    const char* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed);
}

class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T Value;
};

class PipboyMemberTable {
    struct Entry {
        BSFixedString Key;
        PipboyValue* Value;
        Entry* pNext;
    };

    const Entry* Find(const BSFixedString& key) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.data()), 0);
        const Entry* match = nullptr;
        if (pEntries) {
            const Entry* entry = &pEntries[crc & (Capacity - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pSentinel);
            }
        }
        return match;
    }

    unsigned char TableState[0xc];
    unsigned int Capacity;
    unsigned char AllocatorState[8];
    const Entry* pSentinel;
    unsigned char PoolState[8];
    Entry* pEntries;

public:
    template <class T>
    bool GetAt(const BSFixedString& key, const T*& value) const {
        if (const Entry* entry = Find(key)) {
            value = static_cast<const T*>(entry->Value);
            return true;
        }
        return false;
    }
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const {
        const PipboyPrimitiveValue<T>* value = nullptr;
        Members.GetAt(name, value);
        return value;
    }

private:
    PipboyMemberTable Members;
};

class MapMarker {
public:
    enum MARKER_SCOPE { kLocal, kWorld };
};

enum MARKER_TYPE { kPlayer = 0x56 };

class PipboyMapData {
public:
    const PipboyObject& GetPlayerMarker(MapMarker::MARKER_SCOPE scope) const;
};

extern "C" const PipboyObject& FUN_140c23640(const PipboyMapData*, MapMarker::MARKER_SCOPE);

inline const PipboyObject& PipboyMapData::GetPlayerMarker(MapMarker::MARKER_SCOPE scope) const {
    return FUN_140c23640(this, scope);
}

class PipboyDataManager {
    unsigned char DataGroups[0x7f0];

public:
    PipboyMapData MapData;
};

extern "C" const PipboyDataManager* DAT_1458d0af0;
extern "C" const BSFixedString DAT_145a696f0;
extern "C" const char DAT_142c4bb83[];

class PipboyMapMenu {
public:
    void UpdatePlayerMarker(Scaleform::GFx::Value& markers, Scaleform::GFx::Movie* movie,
                            MapMarker::MARKER_SCOPE scope);
    static void UpdateMarker(Scaleform::GFx::Value& marker, const PipboyObject& data,
                             const char* name, MARKER_TYPE type);
};

// src: PC_PDB_2019 0x140b87140
void PipboyMapMenu::UpdatePlayerMarker(Scaleform::GFx::Value& markers, Scaleform::GFx::Movie* movie,
                                      MapMarker::MARKER_SCOPE scope) {
    const PipboyObject& marker = DAT_1458d0af0->MapData.GetPlayerMarker(scope);
    Scaleform::GFx::Value value;
    movie->CreateObject(&value);
    UpdateMarker(value, marker, DAT_142c4bb83, kPlayer);
    value.SetMember("rotation", Scaleform::GFx::Value(marker.GetPrimitiveMember<float>(DAT_145a696f0)->Value));
    markers.PushBack(value);
}
}   // namespace f4m_140b87140

// @f4 0x140b872d0
namespace f4m_140b872d0 {
// Pip-Boy map: when the player has placed a custom map marker, adds it to the marker array shown by the map.

namespace Scaleform { namespace GFx {
class Movie;

// Scaleform GFx::Value as laid out in the game: object interface, type, payload, aux data.
class Value {
public:
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (symbol name)
        bool PushBack(void* data, const Value& value);
        // src: PC_PDB_2019 (symbol name)
        void ObjectRelease(Value* value, void* data);
    };

    enum {
        kType_Undefined = 0,
        kManagedBit = 0x40
    };

    Value() : objectInterface(0), type(kType_Undefined) {}
    ~Value()
    {
        if (IsManaged()) {
            objectInterface->ObjectRelease(this, value.data);
        }
    }

    bool IsManaged() const { return (type & kManagedBit) != 0; }
    bool PushBack(const Value& element) { return objectInterface->PushBack(value.data, element); }

    ObjectInterface* objectInterface;  // 00
    uint32_t type;                     // 08
    union ValueUnion {
        void* data;
        double number;
    } value;           // 10
    uint64_t dataAux;  // 18
};
} }

// Creates an ActionScript object in the movie.
void FUN_1420ff480(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* object, const char* className,
                   const Scaleform::GFx::Value* args, uint32_t argCount);

namespace BSCRC32 {
    // src: PC_PDB_2019 (symbol name)
    void GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed);
}

// src: modding community (class name)
class BSFixedString {
public:
    const char* data;
};

extern BSFixedString DAT_145a696f8;

// src: RTTI (class name)
class PipboyValue {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: RTTI (class name)
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T value;
};

// The member table of a Pip-Boy object, keyed by member name.
class PipboyMemberTable {  // src: reasoned name
public:
    // One slot of the table; next is null while the slot is free.
    struct Entry {
        BSFixedString key;
        PipboyValue* value;
        Entry* next;
    };

    Entry* GetEntry(uint32_t hash) const
    {
        return entries ? &entries[hash & (capacity - 1)] : 0;
    }

    Entry* Find(const BSFixedString& name) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(name.data), 0);
        Entry* found = 0;
        Entry* entry = GetEntry(hash);
        if (entry && entry->next) {
            do {
                if (entry->key.data == name.data) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return found;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

// src: RTTI (class name)
class PipboyObject : public PipboyValue {
public:
    PipboyValue* GetMember(const BSFixedString& name) const
    {
        PipboyValue* member = 0;
        PipboyMemberTable::Entry* entry = members.Find(name);
        if (entry) {
            member = entry->value;
        }
        return member;
    }

    PipboyMemberTable members;  // src: reasoned name
};

namespace MapMarker {
    enum MARKER_SCOPE {
        kScope_World,  // src: reasoned name
        kScope_Local   // src: reasoned name
    };
}

enum MARKER_TYPE {
    kMarkerType_PlayerSet = 0x55  // src: reasoned name
};

// Holds the Pip-Boy map's local and world marker objects.
struct PipboyMapMarkers_140b872d0 {  // src: reasoned name
    uint64_t unk00;
};

PipboyObject* FUN_140c23670(PipboyMapMarkers_140b872d0* markers, MapMarker::MARKER_SCOPE scope);

struct Unknown1458d0af0 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    PipboyMapMarkers_140b872d0 mapMarkers;  // src: reasoned name
};

extern Unknown1458d0af0* DAT_1458d0af0;

// src: RTTI (class name)
class PipboyMapMenu {
public:
    void UpdateCustomMarker(Scaleform::GFx::Value& markers, Scaleform::GFx::Movie* movie,
                            MapMarker::MARKER_SCOPE scope);
    // src: PC_PDB_2019 (symbol name)
    static void UpdateMarker(Scaleform::GFx::Value& marker, const PipboyObject& object, const char* name,
                             MARKER_TYPE type);
};

// src: PC_PDB_2019 0x140b872d0
void PipboyMapMenu::UpdateCustomMarker(Scaleform::GFx::Value& markers, Scaleform::GFx::Movie* movie,
                                       MapMarker::MARKER_SCOPE scope)
{
    PipboyObject* markerObject = FUN_140c23670(&DAT_1458d0af0->mapMarkers, scope);
    PipboyValue* isSet = markerObject->GetMember(DAT_145a696f8);
    if (static_cast<PipboyPrimitiveValue<bool>*>(isSet)->value) {
        Scaleform::GFx::Value marker;
        FUN_1420ff480(movie, &marker, 0, 0, 0);
        UpdateMarker(marker, *markerObject, "$PlayerSetMarkerName", kMarkerType_PlayerSet);
        markers.PushBack(marker);
    }
}
}   // namespace f4m_140b872d0

// @f4 0x140b87410
namespace f4m_140b87410 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    ~Value() {
        if ((static_cast<unsigned char>(Type >> 6) & 1) != 0)
            pObjectInterface->ObjectRelease(this, Data);
    }

    bool PushBack(const Value& value) { return pObjectInterface->PushBack(Data, value); }

private:
    class ObjectInterface {
    public:
        bool PushBack(void* object, const Value& value);
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType : unsigned int { VT_Undefined };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* Data;
    uint64_t DataAux;
};

class Movie {
public:
    void CreateObject(Value* value, const char* className = nullptr, const Value* args = nullptr, unsigned int count = 0);
};
}
}

extern "C" void FUN_1420ff480(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value,
                             const char* className, const Scaleform::GFx::Value* args, unsigned int count);

inline void Scaleform::GFx::Movie::CreateObject(Value* value, const char* className,
                                               const Value* args, unsigned int count) {
    FUN_1420ff480(this, value, className, args, count);
}

class BSFixedString {
public:
    const char* data() const { return pData; }
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    const char* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed);
}

class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T Value;
};

class PipboyMemberTable {
    struct Entry {
        BSFixedString Key;
        PipboyValue* Value;
        Entry* pNext;
    };

    const Entry* Find(const BSFixedString& key) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.data()), 0);
        const Entry* match = nullptr;
        if (pEntries) {
            const Entry* entry = &pEntries[crc & (Capacity - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pSentinel);
            }
        }
        return match;
    }

    unsigned char TableState[0xc];
    unsigned int Capacity;
    unsigned char AllocatorState[8];
    const Entry* pSentinel;
    unsigned char PoolState[8];
    Entry* pEntries;

public:
    template <class T>
    bool GetAt(const BSFixedString& key, const T*& value) const {
        if (const Entry* entry = Find(key)) {
            value = static_cast<const T*>(entry->Value);
            return true;
        }
        return false;
    }
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const {
        const PipboyPrimitiveValue<T>* value = nullptr;
        Members.GetAt(name, value);
        return value;
    }

private:
    PipboyMemberTable Members;
};

class MapMarker {
public:
    enum MARKER_SCOPE { kLocal, kWorld };
};

enum MARKER_TYPE { kPowerArmor = 0x57 };

class PipboyMapData {
public:
    const PipboyObject& GetPowerArmorMarker(MapMarker::MARKER_SCOPE scope) const;
};

class PipboyDataManager {
    unsigned char DataGroups[0x7f0];

public:
    PipboyMapData MapData;
};

extern "C" const PipboyDataManager* DAT_1458d0af0;
extern "C" const BSFixedString DAT_145a696f8;

class PipboyMapMenu {
public:
    void UpdatePowerArmorMarker(Scaleform::GFx::Value& markers, Scaleform::GFx::Movie* movie,
                                MapMarker::MARKER_SCOPE scope);
    static void UpdateMarker(Scaleform::GFx::Value& marker, const PipboyObject& data,
                             const char* name, MARKER_TYPE type);
};

// src: PC_PDB_2019 0x140b87410
void PipboyMapMenu::UpdatePowerArmorMarker(Scaleform::GFx::Value& markers, Scaleform::GFx::Movie* movie,
                                         MapMarker::MARKER_SCOPE scope) {
    const PipboyObject& marker = DAT_1458d0af0->MapData.GetPowerArmorMarker(scope);
    if (marker.GetPrimitiveMember<bool>(DAT_145a696f8)->Value) {
        Scaleform::GFx::Value value;
        movie->CreateObject(&value);
        UpdateMarker(value, marker, "$PowerArmorMarkerName", kPowerArmor);
        markers.PushBack(value);
    }
}
}   // namespace f4m_140b87410

// @f4 0x140b87550
namespace f4m_140b87550 {
// Writes one Pipboy map marker (index, name, type, position and, when
// present, height state) into a Scaleform object.

struct GFxValue;
void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);

struct FixedText
{
    const char* data;
};

struct MemberValue
{
    void*    vtable;
    uint64_t unk08[2];
};

template <class T>
struct PrimitiveValue : MemberValue
{
    T value;                     // 18

    T GetValue() const { return value; }
};

struct MemberEntry
{
    const char*  key;
    MemberValue* value;
    MemberEntry* next;
};

struct PipboyObject
{
    uint8_t      pad00[0x24];
    uint32_t     capacity;       // 24
    uint64_t     unk28;
    MemberEntry* sentinel;       // 30
    uint64_t     unk38;
    MemberEntry* entries;        // 40

    MemberEntry* FindEntry(const char* key, uint32_t hash)
    {
        MemberEntry* result = 0;
        MemberEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return result;
    }

    MemberValue* Find(const FixedText& name)
    {
        MemberValue* result = 0;
        uint32_t hash;
        FUN_141b10830(&hash, name.data, 0);
        if (entries) {
            MemberEntry* entry = FindEntry(name.data, hash);
            if (entry)
                result = entry->value;
        }
        return result;
    }
};

struct ObjectWithValue28
{
    uint8_t        pad00[0x18];
    PipboyObject** items;        // 18
};


void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);
const char* FUN_141b42900(const FixedText* text);
extern FixedText DAT_145a696d8;
extern FixedText DAT_145a696e0;
extern FixedText DAT_145a696e8;
extern "C" const char DAT_142c7b718[];
extern "C" const char DAT_142c7b714[];
uint32_t FUN_140c47b10(PipboyObject* object);


struct TextBase_FUN_141b427e0 : FixedText
{
    ~TextBase_FUN_141b427e0();
};

struct TextCopy_FUN_141b42770 : TextBase_FUN_141b427e0
{
    TextCopy_FUN_141b42770(const TextCopy_FUN_141b42770& source);
};

struct TextRef_FUN_141b427c0 : TextBase_FUN_141b427e0
{
    TextRef_FUN_141b427c0(const FixedText& source);
    const char* c_str() const { return FUN_141b42900(this); }
};
void FUN_1420ff480(void* movie, GFxValue* out, const char* className, const GFxValue* args, uint32_t argCount);
void FUN_1420ff050(void* movie, GFxValue* out);
bool FUN_1420d05e0(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void FUN_1420b9c80(void* objInterface, GFxValue* val, void* data);
bool FUN_1420c2970(void* objInterface, void* data, const GFxValue* val);
ObjectWithValue28* FUN_140b85640(PipboyObject* object, FixedText* name);
uint32_t ReadValue28(const ObjectWithValue28* object);

struct GFxValue
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    GFxValue(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    GFxValue(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }
    GFxValue(double v) : pObjectInterface(0), type(5) { value.nValue = v; }
    GFxValue(const char* s) : pObjectInterface(0), type(6) { value.pString = s; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            FUN_1420b9c80(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const GFxValue& val)
    {
        return FUN_1420d05e0(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const GFxValue& val)
    {
        return FUN_1420c2970(pObjectInterface, value.pData, &val);
    }
};

struct EntryContext
{
    void**    movie;             // 00
    GFxValue* list;              // 08
};

inline MemberEntry* FindEntry(PipboyObject* object, const char* key, uint32_t hash)
{
    MemberEntry* entry = &object->entries[hash & (object->capacity - 1)];
    if (entry && entry->next) {
        while (entry->key != key) {
            entry = entry->next;
            if (!entry || entry == object->sentinel) {
                entry = 0;
                break;
            }
        }
    } else {
        entry = 0;
    }
    return entry;
}

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

void FUN_140b87550(GFxValue* target, PipboyObject* object, const char* name, uint32_t type)
{
    target->SetMember("arrayIndex", FUN_140c47b10(object));
    target->SetMember("name", name);
    target->SetMember("type", type);
    target->SetMember(DAT_142c7b718, (double)FindMember<float>(object, DAT_145a696d8)->value);
    target->SetMember(DAT_142c7b714, (double)FindMember<float>(object, DAT_145a696e0)->value);
    PrimitiveValue<uint8_t>* height = FindMember<uint8_t>(object, DAT_145a696e8);
    if (height)
        target->SetMember("heightState", (uint32_t)height->value);
}
}   // namespace f4m_140b87550
