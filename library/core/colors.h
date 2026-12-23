#pragma once

#include <algorithm>
#include <inttypes.h>
#include "distribution/luts/lut.hpp"
#include "platform/includes/utils.hpp"

#define CONV8TO12 4096 / 255
#define CONV12TO8 255 / 4096

// Colors currently fulfill 2 purposes:
// 1. act as a struct to store color data. This can be used by the
// transfer function to convert different color spaces.
// 2. as a method to create patterns: layer colors on top of each other
// I have chosen to combine both things into a single set of classes.
// Colors should support operators to convert themselves to other other
// colors. This will be used by then transfer function when casting one
// color to another
// They need to have a default constructor that initializes to color
// to black. And also a constructor to provide values for all their channels.
// the method dim() is used to to decrease the brightness, for example
// by the faders of the apc mini.
// RGBA is the most advanced color, it supports alpha, color blending,
// color addition etc. I use RGBA a lot to create contents for patterns
// and then cast to RGB to send it out to the leds.
class Color
{
};

class Monochrome;
class RGB;
class RGBW;
class GRBW;
class GRB;
class BGR;
class RBG;
class GBR;
class Monochrome12;
class RGB12;
class RGBA;
class RGBAmber;
class RGBWAmber;
class RGBWAmberUV;
class RGBWAmberUVDim;
class Miniwash7;
class Derby;
class Strobe;
class Effect;

class Monochrome : Color
{
public:
    // we need an empty constructor that creates a black color
    Monochrome()
    {
        this->L = 0;
    }

    Monochrome(uint8_t L)
    {
        this->L = L;
    }

    inline void ApplyLut(LUT *lut)
    {
        L = lut->luts[0][L];
    }

    inline void dim(uint8_t value)
    {
        L = (L * value) >> 8;
    }

    operator RGB();
    operator GRB();
    operator RGB12();
    operator Monochrome12();

    Monochrome operator+(Monochrome other)
    {
        // layering is implemented as HTP
        return Monochrome(std::max(L, other.L));
    }

    Monochrome &operator+=(const Monochrome &other)
    {
        // layering is implemented as HTP
        L = std::max(L, other.L);
        return *this;
    }

    Monochrome operator*(float scale)
    {
        return Monochrome(Utils::constrain(L * scale, 0, 0xFF));
    }
    Monochrome operator/(float scale)
    {
        return Monochrome(Utils::constrain(L / scale, 0, 0xFF));
    }

    uint8_t L;
};

class RGB : Color
{
public:
    RGB()
    {
        this->R = 0;
        this->G = 0;
        this->B = 0;
    }

    RGB(uint8_t R, uint8_t G, uint8_t B)
    {
        this->R = R;
        this->G = G;
        this->B = B;
    }

    RGB(uint32_t hex)
    {
        this->R = (hex >> 16) & 0xFF;
        this->G = (hex >> 8) & 0xFF;
        this->B = hex & 0xFF;
    }

    inline void ApplyLut(LUT *lut)
    {
        R = lut->luts[0 % lut->Dimension][R];
        G = lut->luts[1 % lut->Dimension][G];
        B = lut->luts[2 % lut->Dimension][B];
    }

    inline void dim(uint8_t value)
    {
        R = (R * value) >> 8;
        G = (G * value) >> 8;
        B = (B * value) >> 8;
    }

    operator RGB12();
    operator GRB();
    operator BGR();
    operator RBG();
    operator GBR();
    operator Monochrome();
    operator Monochrome12();
    operator RGBA();
    operator GRBW();
    operator RGBW();

    uint8_t R, G, B;
};

class GRB : Color
{
public:
    GRB()
    {
        this->G = 0;
        this->R = 0;
        this->B = 0;
    }

    GRB(uint8_t G, uint8_t R, uint8_t B)
    {
        this->G = G;
        this->R = R;
        this->B = B;
    }

    inline void ApplyLut(LUT *lut)
    {
        G = lut->luts[1 % lut->Dimension][G];
        R = lut->luts[0 % lut->Dimension][R];
        B = lut->luts[2 % lut->Dimension][B];
    }

    inline void dim(uint8_t value)
    {
        G = (G * value) >> 8;
        R = (R * value) >> 8;
        B = (B * value) >> 8;
    }

    operator RGB12();
    operator RGB();
    operator Monochrome();
    operator Monochrome12();

    uint8_t G, R, B;
};

class BGR : Color
{
public:
    BGR()
    {
        this->B = 0;
        this->G = 0;
        this->R = 0;
    }

    BGR(uint8_t B, uint8_t G, uint8_t R)
    {
        this->B = B;
        this->G = G;
        this->R = R;
    }

    inline void ApplyLut(LUT *lut)
    {
        G = lut->luts[1 % lut->Dimension][G];
        R = lut->luts[0 % lut->Dimension][R];
        B = lut->luts[2 % lut->Dimension][B];
    }

    inline void dim(uint8_t value)
    {
        G = (G * value) >> 8;
        R = (R * value) >> 8;
        B = (B * value) >> 8;
    }

    operator RGB12();
    operator RGB();
    operator Monochrome();
    operator Monochrome12();

    uint8_t B, G, R;
};

class RBG : Color
{
public:
    RBG()
    {
        this->R = 0;
        this->B = 0;
        this->G = 0;
        
    }

    RBG(uint8_t R, uint8_t B, uint8_t G)
    {   
        this->R = R;
        this->B = B;
        this->G = G;
    }

    inline void ApplyLut(LUT *lut)
    {
        R = lut->luts[0 % lut->Dimension][R];
        B = lut->luts[2 % lut->Dimension][B];
        G = lut->luts[1 % lut->Dimension][G];
    }

    inline void dim(uint8_t value)
    {
        R = (R * value) >> 8;
        B = (B * value) >> 8;
        G = (G * value) >> 8;
    }

    uint8_t R, B, G;
};

class GBR : Color
{
public:
    GBR()
    {
        this->G = 0;
        this->B = 0;
        this->R = 0;
        
    }

    GBR(uint8_t G, uint8_t B, uint8_t R)
    {   
        this->G = G;
        this->B = B;
        this->R = R;
    }

    inline void ApplyLut(LUT *lut)
    {
        G = lut->luts[0 % lut->Dimension][G];
        B = lut->luts[1 % lut->Dimension][B];
        R = lut->luts[2 % lut->Dimension][R];
    }

    inline void dim(uint8_t value)
    {
        G = (G * value) >> 8;
        B = (B * value) >> 8;
        R = (R * value) >> 8;
    }

    uint8_t G, B, R;
};

class RGB12 : Color
{
public:
    RGB12()
    {
        this->R = 0;
        this->G = 0;
        this->B = 0;
    }

    RGB12(uint16_t R, uint16_t G, uint16_t B)
    {
        this->R = R;
        this->G = G;
        this->B = B;
    }

    inline void ApplyLut(LUT *lut)
    {
        // i choose to scale down the values before i do a lookup in the lut.
        // This means that a 12bit lut also only has 256 entries
        // if there were inputs that provided actual 12 bit values then this
        // would mean the values get quantized. But as far as i can see that
        // wont happen any time soon, and the only 12 bit values are upscaled
        // 8bit values. Scaling them back down allows smaller luts, and thus
        // saves almost 4k in ram that would otherwise be used for nothing.
        R = lut->luts[0 % lut->Dimension][R * CONV12TO8];
        G = lut->luts[1 % lut->Dimension][G * CONV12TO8];
        B = lut->luts[2 % lut->Dimension][B * CONV12TO8];
    }

    inline void dim(uint8_t value)
    {
        R = (R * value) >> 8;
        G = (G * value) >> 8;
        B = (B * value) >> 8;
    }

    operator RGB();
    operator GRB();
    operator Monochrome();
    operator Monochrome12();

    uint16_t R, G, B;
};

class GRBW : Color
{
public:
    GRBW()
    {
        this->R = 0;
        this->G = 0;
        this->B = 0;
        this->W = 0;
    }

    GRBW(uint8_t G, uint8_t R, uint8_t B, uint8_t W)
    {
        this->R = R;
        this->G = G;
        this->B = B;
        this->W = W;
    }

    inline void ApplyLut(LUT *lut)
    {
        G = lut->luts[0 % lut->Dimension][G];
        R = lut->luts[1 % lut->Dimension][R];
        B = lut->luts[2 % lut->Dimension][B];
        W = lut->luts[3 % lut->Dimension][W];
    }

    inline void dim(uint8_t value)
    {
        R = (R * value) >> 8;
        G = (G * value) >> 8;
        B = (B * value) >> 8;
        W = (W * value) >> 8;
    }

    uint8_t G, R, B, W;
};

class RGBW : Color
{
public:
    RGBW()
    {
        this->R = 0;
        this->G = 0;
        this->B = 0;
        this->W = 0;
    }

    RGBW(uint8_t R, uint8_t G, uint8_t B, uint8_t W)
    {
        this->R = R;
        this->G = G;
        this->B = B;
        this->W = W;
    }

    inline void ApplyLut(LUT *lut)
    {
        R = lut->luts[0 % lut->Dimension][R];
        G = lut->luts[1 % lut->Dimension][G];
        B = lut->luts[2 % lut->Dimension][B];
        W = lut->luts[3 % lut->Dimension][W];
    }

    inline void dim(uint8_t value)
    {
        R = (R * value) >> 8;
        G = (G * value) >> 8;
        B = (B * value) >> 8;
        W = (W * value) >> 8;
    }

    uint8_t R, G, B, W;
};

class Monochrome12 : Color
{
public:
    Monochrome12()
    {
        this->L = 0;
    }

    Monochrome12(uint16_t L)
    {
        this->L = L;
    }

    inline void ApplyLut(LUT *lut)
    {
        // i choose to scale down the values before i do a lookup in the lut.
        // This means that a 12bit lut also only has 256 entries
        // if there were inputs that provided actual 12 bit values then this
        // would mean the values get quantized. But as far as i can see that
        // wont happen any time soon, and the only 12 bit values are upscaled
        // 8bit values. Scaling them back down allows smaller luts, and thus
        // saves almost 4k in ram that would otherwise be used for nothing.
        L = lut->luts[0][L * CONV12TO8];
    }

    inline void dim(uint8_t value)
    {
        L = (L * value) >> 8;
    }

    operator RGB();
    operator GRB();
    operator RGB12();
    operator Monochrome();

    uint16_t L;
};

class HSL : Color
{
public:
    HSL()
    {
        this->H = 0;
        this->S = 0;
        this->L = 0;
    }

    HSL(uint8_t H, uint8_t S, uint8_t L)
    {
        this->H = H;
        this->S = S;
        this->L = L;
    }

    // inline void ApplyLut(LUT* lut)
    // {
    //     R = lut->luts[0%lut->Dimension][R];
    //     G = lut->luts[1%lut->Dimension][G];
    //     B = lut->luts[2%lut->Dimension][B];
    // }

    inline void dim(uint8_t value)
    {
        // FIXME this is not the the correct way to dim HSL,
        // because for example whites will dim via a fully saturated color now
        // the should become less white
        L = (L * value) >> 8;
    }

    operator RGB();
    operator Monochrome();

    uint8_t H, S, L;
};

class Hue : Color
{
public:
    Hue()
    {
        this->H = 0;
    }

    Hue(uint8_t H)
    {
        this->H = H;
    }

    operator RGB();
    operator RGBA();

    uint8_t H;
};

class HSV : Color
{
public:
    HSV()
    {
        this->H = 0;
        this->S = 0;
        this->V = 0;
    }

    HSV(uint8_t H, uint8_t S, uint8_t V)
    {
        this->H = H;
        this->S = S;
        this->V = V;
    }

    // inline void ApplyLut(LUT* lut)
    // {
    //     R = lut->luts[0%lut->Dimension][R];
    //     G = lut->luts[1%lut->Dimension][G];
    //     B = lut->luts[2%lut->Dimension][B];
    // }

    inline void dim(uint8_t value)
    {
        // is the the correct way to dim HSL?
        V = (V * value) >> 8;
    }

    operator RGB();
    operator Monochrome();

    uint8_t H, S, V;
};

class RGBA : Color
{
public:
    RGBA()
    {
        this->R = 0;
        this->G = 0;
        this->B = 0;
        this->A = 0;
    }

    RGBA(uint8_t R, uint8_t G, uint8_t B, uint8_t A)
    {
        this->R = R;
        this->G = G;
        this->B = B;
        this->A = A;
    }

    inline void dim(uint8_t value)
    {
        A = (A * value) / 0xFF;
    }

    operator RGB();
    operator GRB();
    operator BGR();
    operator RBG();
    operator GBR();
    operator RGBW();
    operator GRBW();
    operator RGBWAmber();
    operator RGBAmber();
    operator RGBWAmberUV();

    // overload some operators to quickly apply some blend modes
    // https://en.wikipedia.org/wiki/Blend_modes#Normal_blend_mode

    // overload to + operator, so you can use color1 + color2 to stack 2 colors on top of eachother
    // normal blend mode
    // https://en.wikipedia.org/wiki/Alpha_compositing
    RGBA operator+(RGBA other)
    {
        RGBA result = RGBA(*this);
        result += other;
        return result;
    }

    RGBA &operator+=(const RGBA &other)
    {
        // this = bottom
        // other = top
        if (other.A == 0)
            return *this;
        if (other.A == 255)
        {
            R = other.R;
            G = other.G;
            B = other.B;
            A = other.A;
            return *this;
        }
        if (A == 0)
        { 
            R = other.R;
            G = other.G;
            B = other.B;
            A = other.A;
            return *this;
        }

        // outA should be divided by 255, but i left it scaled up here, so i dont lose precision.
        // this was very noticeable when mixing two colors with low A
        int outA = other.A * 255 + (this->A * (255 - other.A));
        if (outA == 0)
        {
            this->R = 0;
            this->G = 0;
            this->B = 0;
            this->A = 0;
            return *this;
        }

        this->R = ((other.R * other.A) * 255 + (this->R * this->A) * (255 - other.A)) / outA;
        this->G = ((other.G * other.A) * 255 + (this->G * this->A) * (255 - other.A)) / outA;
        this->B = ((other.B * other.A) * 255 + (this->B * this->A) * (255 - other.A)) / outA;

        this->A = outA / 255;
        return *this;
    }

    RGBA operator*(float scale)
    {
        return RGBA(R, G, B, Utils::constrain(A * scale, 0, 0xFF));
    }

    RGBA operator*=(float scale)
    {
        A = Utils::constrain(A * scale, 0, 0xFF);
        return *this;
    }

    RGBA operator/(float scale)
    {
        return RGBA(R, G, B, Utils::constrain(A / scale, 0, 0xFF));
    }

    RGBA operator/=(float scale)
    {
        A = Utils::constrain(A / scale, 0, 0xFF);
        return *this;
    }

    uint8_t R, G, B, A;
};

class RGBWAmber : Color
{
public:
    RGBWAmber()
    {
        this->R = 0;
        this->G = 0;
        this->B = 0;
        this->W = 0;
        this->A = 0;
        // this->U = 0;
    }

    RGBWAmber(uint8_t R, uint8_t G, uint8_t B, uint8_t W, uint8_t A) //, uint8_t U)
    {
        this->R = R;
        this->G = G;
        this->B = B;
        this->W = W;
        this->A = A;
        // this->U = U;
    }

    inline void ApplyLut(LUT *lut)
    {
        R = lut->luts[0 % lut->Dimension][R];
        G = lut->luts[1 % lut->Dimension][G];
        B = lut->luts[2 % lut->Dimension][B];
        W = lut->luts[3 % lut->Dimension][W];
        A = lut->luts[4 % lut->Dimension][A];
        // U = lut->luts[5 % lut->Dimension][U];
    }

    inline void dim(uint8_t value)
    {
        R = (R * value) >> 8;
        G = (G * value) >> 8;
        B = (B * value) >> 8;
        W = (W * value) >> 8;
        A = (A * value) >> 8;
        // U = (U * value) >> 8;
    }

    uint8_t R = 0, G = 0, B = 0, W = 0, A = 0; //, U;
};

class RGBAmber : Color
{
public:
    RGBAmber()
    {
        this->R = 0;
        this->G = 0;
        this->B = 0;
        this->A = 0;
    }

    RGBAmber(uint8_t R, uint8_t G, uint8_t B, uint8_t A) //, uint8_t U)
    {
        this->R = R;
        this->G = G;
        this->B = B;
        this->A = A;
    }

    inline void ApplyLut(LUT *lut)
    {
        R = lut->luts[0 % lut->Dimension][R];
        G = lut->luts[1 % lut->Dimension][G];
        B = lut->luts[2 % lut->Dimension][B];
        A = lut->luts[3 % lut->Dimension][A];
        // U = lut->luts[4 % lut->Dimension][U];
    }

    inline void dim(uint8_t value)
    {
        R = (R * value) >> 8;
        G = (G * value) >> 8;
        B = (B * value) >> 8;
        A = (A * value) >> 8;
    }

    uint8_t R = 0, G = 0, B = 0, A = 0;
};


class RGBWAmberUV : Color
{
public:
    RGBWAmberUV()
    {
        this->R = 0;
        this->G = 0;
        this->B = 0;
        this->W = 0;
        this->A = 0;
        this->U = 0;
    }

    RGBWAmberUV(uint8_t R, uint8_t G, uint8_t B, uint8_t W, uint8_t A, uint8_t U)
    {
        this->R = R;
        this->G = G;
        this->B = B;
        this->W = W;
        this->A = A;
        this->U = U;
    }

    RGBWAmberUV(RGBWAmber col, uint8_t U)
    {
        this->R = col.R;
        this->G = col.G;
        this->B = col.B;
        this->W = col.W;
        this->A = col.A;
        this->U = U;
    }

    inline void ApplyLut(LUT *lut)
    {
        R = lut->luts[0 % lut->Dimension][R];
        G = lut->luts[1 % lut->Dimension][G];
        B = lut->luts[2 % lut->Dimension][B];
        W = lut->luts[3 % lut->Dimension][W];
        A = lut->luts[4 % lut->Dimension][A];
        U = lut->luts[5 % lut->Dimension][U];
    }

    inline void dim(uint8_t value)
    {
        R = (R * value) >> 8;
        G = (G * value) >> 8;
        B = (B * value) >> 8;
        W = (W * value) >> 8;
        A = (A * value) >> 8;
        U = (U * value) >> 8;
    }

    uint8_t R = 0, G = 0, B = 0, W = 0, A = 0, U = 0;
};

class RGBWAmberUVDim : Color
{
public:
    RGBWAmberUVDim()
    {
        this->R = 0;
        this->G = 0;
        this->B = 0;
        this->W = 0;
        this->A = 0;
        this->U = 0;
        this->Dim = 255;

    }

    RGBWAmberUVDim(uint8_t R, uint8_t G, uint8_t B, uint8_t W, uint8_t A, uint8_t U, uint8_t Dim)
    {
        this->R = R;
        this->G = G;
        this->B = B;
        this->W = W;
        this->A = A;
        this->U = U;
        this->Dim = Dim;
    }

    RGBWAmberUVDim(RGBA col, uint8_t U=0, uint8_t Dim=255)
    {
        RGBWAmber col2 = col;
        this->R = col2.R;
        this->G = col2.G;
        this->B = col2.B;
        this->W = col2.W;
        this->A = col2.A;
        this->U = U;
        this->Dim = Dim;
    }

    inline void ApplyLut(LUT *lut)
    {
        R = lut->luts[0 % lut->Dimension][R];
        G = lut->luts[1 % lut->Dimension][G];
        B = lut->luts[2 % lut->Dimension][B];
        W = lut->luts[3 % lut->Dimension][W];
        A = lut->luts[4 % lut->Dimension][A];
        U = lut->luts[5 % lut->Dimension][U];
        Dim = lut->luts[6 % lut->Dimension][Dim];
    }

    inline void dim(uint8_t value)
    {
        R = (R * value) >> 8;
        G = (G * value) >> 8;
        B = (B * value) >> 8;
        W = (W * value) >> 8;
        A = (A * value) >> 8;
        U = (U * value) >> 8;
    }

    uint8_t R = 0, G = 0, B = 0, W = 0, A = 0, U = 0, Dim = 255;
};

class MovingHead : Color
{
public:
    MovingHead()
    {
    }

    // pan/tilt angles in degrees
    MovingHead(float pan, float tilt, RGBA color, uint8_t uv = 0)
    {
        this->pan = pan;
        this->tilt = tilt;
        this->color = color;
        this->uv = uv;
    }

    inline void dim(uint8_t value)
    {
        color.dim(value);
    }

    MovingHead operator+(MovingHead other)
    {
        MovingHead result = MovingHead(*this);
        result += other;
        return result;
    }

    MovingHead &operator+=(const MovingHead &other)
    {
        // this = bottom
        // other = top

        // take LTP values from top layer
        pan += other.pan;
        tilt += other.tilt;

        // HTP for uv channel
        uv = std::max(uv, other.uv);

        // mix RGB colors
        color += other.color;

        return *this;
    }

    MovingHead operator*(float scale)
    {
        return MovingHead(pan, tilt, color * scale, Utils::constrain(uv * scale, 0, 255));
    }

    operator Miniwash7();

    // angles in degrees
    float pan = 0;
    float tilt = 0;
    RGBA color;
    uint8_t uv = 0;
};

class Miniwash7 : Color
{
public:
    Miniwash7()
    {
        this->pan = 0;
        this->tilt = 0;
        this->color = RGBWAmber();
        this->uv = 0;
    }

    Miniwash7(uint16_t pan, uint16_t tilt, RGBWAmber color, uint8_t uv = 0)
    {
        this->pan = pan >> 8;
        this->panfine = (pan & 0xFF) / 8;
        this->tilt = tilt >> 8;
        this->tiltfine = (tilt & 0xFF) / 8;
        this->color = color;
        this->uv = uv;
    }

    inline void dim(uint8_t value)
    {
        color.dim(value);
        uv = uv * value / 255;
    }

    inline void ApplyLut(LUT *lut)
    {
        color.ApplyLut(lut);
    }

    uint8_t pan = 0;
    uint8_t panfine = 0;
    uint8_t tilt = 0;
    uint8_t tiltfine = 0;
    uint8_t padding1 = 0;
    uint8_t strobedim = 255;
    RGBWAmber color;
    uint8_t uv = 0;
    uint8_t dontuse1 = 0;
    uint8_t dontuse2 = 0;
    uint8_t dontuse3 = 0;
};

class Derby : Color
{
public:
    Derby()
    {
        this->function = 0;
        this->motor = 0;
        this->color = RGB();
    }

    Derby(uint8_t function, RGB color, uint8_t motor = 0)
    {
        this->function = function;
        this->motor = motor;
        this->color = color;
    }

    inline void dim(uint8_t value)
    {
        if (function < 200)
        {
            // we are in constant dim, use the built-in dimmer
            function = function * value / 255;
        }
        else
        {
            // we are in strobe mode, use color.dim() to adjust the RGB values
            color.dim(value);
        }
    }

    inline void ApplyLut(LUT *lut)
    {
    }

    uint8_t function = 0;
    RGB color;
    uint8_t motor = 0;
};

class Strobe : Color
{
public:
    Strobe()
    {
        this->brightness = 0;
        this->speed = 0;
    }

    Strobe(uint8_t brightness, uint8_t speed)
    {
        this->brightness = brightness;
        this->speed = speed;
    }

    inline void dim(uint8_t value)
    {
        brightness = brightness * value / 255;
    }

    inline void ApplyLut(LUT *lut)
    {
    }

    uint8_t brightness = 0;
    uint8_t speed = 0;
};

class Effect : Color
{
public:
    // we need an empty constructor that creates a black color
    Effect()
    {
        this->V = 0;
    }

    Effect(uint8_t V)
    {
        this->V = V;
    }

    // The point of Effect is that it does not dim, so it is not affected by the dim sliders
    // You can use this for motors, fog, fire, etc
    inline void ApplyLut(LUT *lut) {}
    inline void dim(uint8_t value) { }

    Effect operator+(Effect other)
    {
        // layering is implemented as HTP
        return Effect(std::max(V, other.V));
    }

    Effect &operator+=(const Effect &other)
    {
        // layering is implemented as HTP
        V = std::max(V, other.V);
        return *this;
    }

    Effect operator*(float scale)
    {
        return Effect(Utils::constrain(V * scale, 0, 0xFF));
    }
    Effect operator/(float scale)
    {
        return Effect(Utils::constrain(V / scale, 0, 0xFF));
    }

    uint8_t V;
};

inline MovingHead::operator Miniwash7()
{
    return Miniwash7(
        (Utils::constrain(pan, -180, 360) + 180) * 0xFFFF / (180 + 360),
        (Utils::constrain(tilt, -90, 90) + 90) * 0xFFFF / 180,
        color,
        uv);
}

inline RGBA::operator RGB() { return RGB(R * A / 255, G * A / 255, B * A / 255); }
inline RGBA::operator GRB() { return GRB(G * A / 255, R * A / 255, B * A / 255); }
inline RGBA::operator BGR() { return BGR(B * A / 255, G * A / 255, R * A / 255); }
inline RGBA::operator RBG() { return RBG(R * A / 255, B * A / 255, G * A / 255); }
inline RGBA::operator GBR() { return GBR(G * A / 255, B * A / 255, R * A / 255); }
inline RGBA::operator RGBW()
{
    uint8_t W = std::min(std::min(R, G), B);
    return RGBW(
        (R - W)* A / 255, 
        (G - W)* A / 255, 
        (B - W)* A / 255, 
        W * A / 255);
}
inline RGBA::operator GRBW()
{
    uint8_t W = std::min(std::min(R, G), B);
    return GRBW(
        (G - W)* A / 255, 
        (R - W)* A / 255, 
        (B - W)* A / 255, 
        W * A / 255);
}
inline RGBA::operator RGBAmber()
{
    // amber = (RGB: 255, 191, 0)
    int amberinred = R * 255 / 255;                 // value 0-255 indicating how much amber we can extract from this channel
    int amberingreen = G * 255 / 191;               // value 0-255 indicating how much amber we can extract from this channel
    uint8_t Amber = std::min(amberinred, amberingreen); // the most amber we can extract from the channels combined
    R = R - Amber;
    G = G - (Amber * 191 / 255);

    return RGBAmber(R * A / 255, G * A / 255, B * A / 255, Amber * A / 255);
}
inline RGBA::operator RGBWAmber()
{
    // return RGBWAmber(R*A/255, G*A/255, B*A/255, 0,0);

    uint8_t Wnew = std::min(std::min(R, G), B);
    uint8_t Rnew = R - Wnew;
    uint8_t Gnew = G - Wnew;
    uint8_t Bnew = B - Wnew;
    // amber = (RGB: 255, 191, 0)
    int amberinred = Rnew * 255 / 255;                 // value 0-255 indicating how much amber we can extract from this channel
    int amberingreen = Gnew * 255 / 191;               // value 0-255 indicating how much amber we can extract from this channel
    uint8_t Anew = std::min(amberinred, amberingreen); // the most amber we can extract from the channels combined
    Rnew = Rnew - Anew;
    Gnew = Gnew - (Anew * 191 / 255);

    return RGBWAmber(Rnew * A / 255, Gnew * A / 255, Bnew * A / 255, Wnew * A / 255, Anew * A / 255);
}
inline RGBA::operator RGBWAmberUV() { return RGBWAmberUV((RGBWAmber) * (this), 0); }

inline Monochrome::operator RGB() { return RGB(L, L, L); }
inline Monochrome::operator RGB12() { return RGB12(L * CONV8TO12, L * CONV8TO12, L * CONV8TO12); }
inline Monochrome::operator Monochrome12() { return Monochrome12(L * CONV8TO12); }
inline Monochrome::operator GRB() { return GRB(L, L, L); }

inline Monochrome12::operator Monochrome() { return Monochrome(L * CONV12TO8); }

inline RGB::operator Monochrome() { return Monochrome((R + G + B) / 3); }
inline RGB::operator RGB12() { return RGB12(R * CONV8TO12, G * CONV8TO12, B * CONV8TO12); }
inline RGB::operator Monochrome12() { return Monochrome12(((R + G + B) * CONV8TO12) / 3); }
inline RGB::operator GRB() { return GRB(G, R, B); }
inline RGB::operator BGR() { return BGR(B, G, R); }
inline RGB::operator RBG() { return RBG(R, B, G); }
inline RGB::operator GBR() { return GBR(G, B, R); }
inline RGB::operator RGBA() { return RGBA(R, G, B, 255); }
inline RGB::operator GRBW()
{
    uint8_t W = std::min(std::min(R, G), B);
    return GRBW(G - W, R - W, B - W, W);
}
inline RGB::operator RGBW()
{
    uint8_t W = std::min(std::min(R, G), B);
    return RGBW(R - W, G - W, B - W, W);
}

inline RGB12::operator Monochrome() { return Monochrome((R + G + B) * CONV12TO8 / 3); }
inline RGB12::operator RGB() { return RGB12(R * CONV12TO8, G * CONV12TO8, B * CONV12TO8); }
inline RGB12::operator Monochrome12() { return Monochrome12((R + G + B) / 3); }
inline RGB12::operator GRB() { return GRB(G * CONV12TO8, R * CONV12TO8, B * CONV12TO8); }

inline GRB::operator Monochrome() { return Monochrome((R + G + B) / 3); }
inline GRB::operator RGB12() { return RGB12(R * CONV8TO12, G * CONV8TO12, B * CONV8TO12); }
inline GRB::operator Monochrome12() { return Monochrome12(((R + G + B) * CONV8TO12) / 3); }
inline GRB::operator RGB() { return RGB(R, G, B); }

inline HSL::operator Monochrome() { return Monochrome(L); }
inline HSV::operator Monochrome() { return Monochrome(V); } // This is not really consitent with the conversion in the line above

inline float hueToRGB(float p, float q, float t)
{
    if (t < 0)
        t += 1;
    if (t > 1)
        t -= 1;
    if (t < 1.f / 6)
        return p + (q - p) * 6 * t;
    if (t < 1.f / 2)
        return q;
    if (t < 2.f / 3)
        return p + (q - p) * (2.f / 3 - t) * 6;
    return p;
}

inline HSL::operator RGB()
{
    float r, g, b, h, s, l;

    // Scale each value to 0.0 - 1.0, from type int:
    h = (float)H / 255.0; // Hue is represented as a range of 360 degrees, mapped on a value range from 0-255
    s = (float)S / 255.0; // Saturation
    l = (float)L / 255.0; // Lightness

    if (s == 0) // Saturation of 0 means a shade of grey
    {
        r = g = b = l;
    }
    else //
    {
        float q = l < 0.5 ? l * (1. + s) : l + s - l * s;
        float p = 2. * l - q;
        r = hueToRGB(p, q, h + 1. / 3);
        g = hueToRGB(p, q, h);
        b = hueToRGB(p, q, h - 1. / 3);
    }

    return RGB(r * 255, g * 255, b * 255);
}

inline Hue::operator RGB()
{
    int WheelPos = 255 - H;
    if (WheelPos < 85)
    {
        return RGB(255 - WheelPos * 3, 0, WheelPos * 3);
    }
    else if (WheelPos < 170)
    {
        WheelPos -= 85;
        return RGB(0, WheelPos * 3, 255 - WheelPos * 3);
    }
    else
    {
        WheelPos -= 170;
        return RGB(WheelPos * 3, 255 - WheelPos * 3, 0);
    }
}
inline Hue::operator RGBA()
{
    return static_cast<RGBA>(static_cast<RGB>(*this));
}

inline HSV::operator RGB()
{
    int H = this->H * 360. / 255.;
    double S = (double)this->S / 255.;
    double V = (double)this->V / 255.;

    double C = S * V;
    double X = C * (1 - abs(fmod(H / 60.0, 2) - 1));
    double m = V - C;
    double Rs, Gs, Bs;

    if (H >= 0 && H < 60)
    {
        Rs = C;
        Gs = X;
        Bs = 0;
    }
    else if (H >= 60 && H < 120)
    {
        Rs = X;
        Gs = C;
        Bs = 0;
    }
    else if (H >= 120 && H < 180)
    {
        Rs = 0;
        Gs = C;
        Bs = X;
    }
    else if (H >= 180 && H < 240)
    {
        Rs = 0;
        Gs = X;
        Bs = C;
    }
    else if (H >= 240 && H < 300)
    {
        Rs = X;
        Gs = 0;
        Bs = C;
    }
    else
    {
        Rs = C;
        Gs = 0;
        Bs = X;
    }

    return RGB((Rs + m) * 255, (Gs + m) * 255, (Bs + m) * 255);
}