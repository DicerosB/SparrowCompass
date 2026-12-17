#include "drivers/teseo-liv3f.h"

TESEO_LIV3F::TESEO_LIV3F(TwoWire* p_i2c) : i2c(p_i2c) {
    
}

void TESEO_LIV3F::begin() {
    // Implement the logic to initialize the Teseo-LIV3F module
}

void TESEO_LIV3F::poll(uint32_t nowUs, SensorFrame& frame) {
    // Implement the logic to update the GNSS data from the Teseo-LIV3F module
}

