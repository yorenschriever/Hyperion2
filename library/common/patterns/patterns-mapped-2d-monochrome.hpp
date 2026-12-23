
#pragma once
#include "hyperion.hpp"
#include "pattern-helpers.hpp"
#include <math.h>
#include <vector>

namespace Mapped2dMonochromePatterns
{

    class Lighthouse : public Pattern<Monochrome>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        LFO<Glow> lfo;
        PixelMap::PolarPtr map;

    public:
        Lighthouse(PixelMap::PolarPtr map)
        {
            this->map = map;
            this->name = "Lighthouse";
        }

        inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            lfo.setPeriod(params->getVelocity(5000, 500));
            lfo.setDutyCycle(params->getSize(0.06, 0.5));

            for (int index = 0; index < std::min(width, (int)map->size()); index++)
            {
                Monochrome color = 255;
                pixels[index] = color * lfo.getValue(-2 * around(map->th(index))) * Utils::rescale(map->r(index), 0, 1, 0, .45) * transition.getValue();
            }
        }
    };

    class GrowingCirclesPattern : public Pattern<Monochrome>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        FadeDown fade[6] = {
            FadeDown(200),
            FadeDown(200),
            FadeDown(200),
            FadeDown(200),
            FadeDown(200),
            FadeDown(200)};
        std::vector<float> radii[6];
        BeatWatcher watcher = BeatWatcher();
        Permute perm;
        int pos = 0;

    public:
        GrowingCirclesPattern(PixelMapPtr map)
        {
            for (int i = 0; i < 6; i++)
            {
                float xc = cos(float(i) / 6 * 2 * M_PI);
                float yc = sin(float(i) / 6 * 2 * M_PI);
                std::transform(map->begin(), map->end(), std::back_inserter(radii[i]), [xc, yc](PixelPosition pos) -> float
                               { return sqrt(pow(pos.x - xc, 2) + pow(pos.y - yc, 2)); });
            }
            this->perm = Permute(map->size());
            this->name = "Growing circles";
        }

        inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            if (watcher.Triggered() && Tempo::GetBeatNumber() % 4 == 0)
            {
                pos = (pos + 1) % 6;
                fade[pos].reset();
            }

            float velocity = params->getVelocity(1000, 100);
            for (int i = 0; i < 6; i++)
                fade[i].duration = params->getSize(400, 50) * velocity / 1000;

            // float density = 481./width;

            for (int i = 0; i < width; i++)
            {
                for (int column = 0; column < 6; column++)
                {
                    float fadePosition = fade[column].getValue(radii[column][i] * velocity);
                    Monochrome color = 255;
                    pixels[i] += color * fadePosition * transition.getValue();
                }
            }
        }
    };

    class LineLaunch : public Pattern<Monochrome>
    {
        FadeDown fade = FadeDown(50);
        BeatWatcher watcher = BeatWatcher();
        PixelMapPtr map;

    public:
        LineLaunch(PixelMapPtr map)
        {
            this->map = map;
            this->name = "Line launch";
        }

        inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
        {
            if (!active && fade.getPhase() == 1)
                return;

            int beatDiv = params->getIntensity(0, 4);
            if (beatDiv > 3)
                beatDiv = 3;
            int divs[] = {8, 4, 2, 1};

            if (watcher.Triggered() && Tempo::GetBeatNumber() % divs[beatDiv] == 0)
                fade.reset();

            float velocity = 100; // params->getVelocity(600, 100);

            for (int i = 0; i < width; i++)
            {
                float fadePosition = fade.getValue((1 + map->y(i)) * velocity);
                Monochrome color = 255;
                pixels[i] += color * fadePosition;
            }
        }
    };

    class DotBeatPattern : public Pattern<Monochrome>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        PixelMap::PolarPtr map;
        FadeDown fade = FadeDown(200);
        BeatWatcher watcher = BeatWatcher();

    public:
        DotBeatPattern(PixelMap::PolarPtr map)
        {
            this->map = map;
            this->name = "Dot beat";
        }

        inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            fade.duration = params->getIntensity(500, 100);

            if (watcher.Triggered())
                fade.reset();

            for (int i = 0; i < map->size(); i++)
            {
                float radius = fade.getValue() * 0.95;
                if (map->r(i) > radius)
                    continue;

                Monochrome color = 255;
                float dim = map->r(i) / radius;
                pixels[i] = color * dim * transition.getValue();
            }
        }
    };

    class HorizontalSin : public Pattern<Monochrome>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        LFO<Glow> lfo;
        PixelMap::PolarPtr map;

    public:
        HorizontalSin(PixelMap::PolarPtr map)
        {
            this->map = map;
            this->name = "Horizontal sin";
        }

        inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            lfo.setPeriod(params->getVelocity(11000, 500));
            lfo.setDutyCycle(params->getSize(0.03, 0.5));
            int amount = params->getAmount(1, 7.99);

            for (int index = 0; index < std::min(width, (int)map->size()); index++)
            {
                Monochrome color = 255;
                pixels[index] = color * lfo.getValue(amount * around(map->th(index))) * transition.getValue();
            }
        }
    };

    class HorizontalSaw : public Pattern<Monochrome>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        LFO<SawDown> lfo;
        PixelMap::PolarPtr map;

    public:
        HorizontalSaw(PixelMap::PolarPtr map)
        {
            this->map = map;
            this->name = "Horzontal saw";
        }

        inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            lfo.setPeriod(params->getVelocity(5000, 500));
            lfo.setDutyCycle(params->getSize(0.06, 1));

            for (int index = 0; index < std::min(width, (int)map->size()); index++)
            {
                Monochrome color = 255;
                float lfoArg = fromTop(map->r(index));
                pixels[index] = color * lfo.getValue(lfoArg) * transition.getValue();
            }
        }
    };

    class RadialSaw : public Pattern<Monochrome>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        LFO<SawDown> lfo;
        PixelMap::PolarPtr map;

    public:
        RadialSaw(PixelMap::PolarPtr map)
        {
            this->map = map;
            this->name = "Radial saw";
        }

        inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            lfo.setPeriod(params->getVelocity(5000, 500));
            lfo.setDutyCycle(params->getSize(0.06, 1));

            for (int index = 0; index < std::min(width, (int)map->size()); index++)
            {
                Monochrome color = 255;
                float lfoArg = around(map->th(index));
                pixels[index] = color * lfo.getValue(lfoArg) * transition.getValue();
            }
        }
    };

    class GrowShrink : public Pattern<Monochrome>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        LFO<SinFast> lfo;
        PixelMap::PolarPtr map;

    public:
        GrowShrink(PixelMap::PolarPtr map)
        {
            this->map = map;
            this->name = "Grow shrink";
        }

        inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            lfo.setPeriod(params->getVelocity(5000, 500));
            float size = params->getSize(0.1, 1.5);
            int offset = params->getOffset(0, 3.99);

            for (int index = 0; index < std::min(width, (int)map->size()); index++)
            {
                float lfoSize = lfo.getValue(Utils::modulus_f(offset * around(map->th(index)))) * size;
                float distance = abs(map->r(index) + 0.07);
                if (distance > lfoSize)
                    continue;

                float distanceAsRatio = 1 - distance / lfoSize;

                pixels[index] = 255 * distanceAsRatio * transition.getValue();
            }
        }
    };

    class RadialFadePattern : public Pattern<Monochrome>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        PixelMap::PolarPtr map;
        FadeDown fade = FadeDown(200);
        // std::vector<float> normalizedRadii;
        BeatWatcher watcher = BeatWatcher();

    public:
        RadialFadePattern(PixelMap::PolarPtr map)
        {
            this->name = "Radial fade";
            this->map = map;
        }

        inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
        {
            fade.duration = params->getIntensity(500, 120);
            int velocity = params->getVelocity(500, 50);

            if (!transition.Calculate(active))
                return;

            if (watcher.Triggered())
            {
                fade.reset();
            }

            for (int i = 0; i < map->size(); i++)
            {
                pixels[i] += 255 * fade.getValue(map->r(i) * velocity) * transition.getValue();
            }
        }
    };

    class HorizontalGradientPattern : public Pattern<Monochrome>
    {
        PixelMapPtr map;
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);

    public:
        HorizontalGradientPattern(PixelMapPtr map)
        {
            this->name = "Horizontal gradient";
            this->map = map;
        }

        inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            for (int index = 0; index < std::min(width, (int)map->size()); index++)
            {
                Monochrome dimmedColor = 255 * transition.getValue();
                pixels[index] += dimmedColor;
            }
        }
    };

    class VerticalGradientPattern : public Pattern<Monochrome>
    {
        PixelMapPtr map;
        Transition transition;

    public:
        VerticalGradientPattern(PixelMapPtr map)
        {
            this->name = "Vertical gradient";
            this->map = map;
        }

        inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            for (int index = 0; index < std::min(width, (int)map->size()); index++)
            {
                Monochrome dimmedColor = 255 * transition.getValue();
                pixels[index] = dimmedColor;
            }
        }
    };

    class RadialGradientPattern : public Pattern<Monochrome>
    {
        PixelMap::PolarPtr map;
        Transition transition;

    public:
        RadialGradientPattern(PixelMap::PolarPtr map)
        {
            this->name = "Radial gradient";
            this->map = map;
        }

        inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            for (int i = 0; i < std::min(width, (int)map->size()); i++)
                pixels[i] = 255 * transition.getValue();
        }
    };

    class AngularFadePattern : public Pattern<Monochrome>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        PixelMap::PolarPtr map;
        FadeDown fade = FadeDown(200);
        BeatWatcher watcher = BeatWatcher();

    public:
        AngularFadePattern(PixelMap::PolarPtr map)
        {
            this->name = "Angular fade";
            this->map = map;
        }

        inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            if (watcher.Triggered())
            {
                fade.reset();
            }

            float velocity = params->getVelocity(500, 100);

            for (int i = 0; i < map->size(); i++)
            {
                fade.duration = 80;
                float th = M_PI - abs(map->th(i));

                float fadePosition = fade.getValue(th * velocity);
                Monochrome color = 255;
                pixels[i] = color * fadePosition * (map->r(i) * 1.5) * transition.getValue();
            }
        }
    };

}
