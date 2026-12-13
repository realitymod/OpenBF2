// Descriptor-attested dice::meme::BfOccupiedVehicleData; path [INFERRED].
// Complete28-slot table936D10 and descriptor9369C8.
#ifndef MENU_BFOCCUPIEDVEHICLEDATA_H
#define MENU_BFOCCUPIEDVEHICLEDATA_H
#include "../External/BFMeme/Data.h"
#if !DEDICATED
#include <map>
namespace dice { namespace meme {
class BfOccupiedVehicleData : public Data {
public:
    explicit BfOccupiedVehicleData(const char* name = nullptr);
    ~BfOccupiedVehicleData() override; // 7C8F90, only map/base destruction
    TypeDescriptor* getType() override;
    unsigned int getObjectSize() override; // 504E70, native sizeof
    bool streamProperties(System*, Stream*) override;
    static TypeDescriptor* getClassType();
    bool setOccupantIcon(int position, int icon); // 7C8DB0; [INFERRED] name
    int getOccupantTexture(System*, int position); // 7C8CC0; System argument unused
private:
    friend struct BfOccupiedVehicleDataFixture;
    std::map<int, int> m_occupantIcons; // PE+8, signed key and icon index
    // Retail allocates 0x30 bytes, which leaves seven handles after the map, yet the
    // constructor loads eight and the getter reads index 7: a heap overflow.
    // [CHOSEN, not recovered] Room for the eighth handle, as PR's bindiff
    // BadMalloc_vptrx936D10 does by raising both allocations to 0x34.
    int m_textures[8]; // PE+14..33; native+10..2F
};
static_assert(sizeof(BfOccupiedVehicleData) == 48, "native x86 Data/map/eight handles");
} }
#endif
#endif
