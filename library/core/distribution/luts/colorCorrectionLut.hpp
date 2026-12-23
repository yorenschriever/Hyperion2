#pragma once
#include "lut.hpp"

//ColorCorrectionLut applies the same gamma correction to all channels, and also
//gives you the option to scale the output of the 3 channels. You can use this if
//get a better white balance.
//This color correction luts follows the color order of the output. I.e.: If You use GRB as output color,
//then color1 will be G. 
template <int DIMENSION=3>
class ColorCorrectionLUT  : public LUT
{
    public:
        template <typename... Colors>
        ColorCorrectionLUT(float gammaCorrection, int maxValue, Colors... colors)
        {
            static_assert(sizeof...(Colors) == DIMENSION, "Number of color arguments must match DIMENSION");
            const uint8_t colorValues[DIMENSION] = { static_cast<uint8_t>(colors)... };
            this->Dimension = DIMENSION;
            luts = new uint16_t*[Dimension];
            for (int color = 0; color < Dimension; color++) {
                luts[color] = lut[color];
                for (int i = 0; i < 256; i++) {
                    lut[color][i] = pow((float)i * colorValues[color] / 255. / 255., gammaCorrection) * maxValue;
                }
            }
        }
    private:
        uint16_t lut[DIMENSION][256];
};