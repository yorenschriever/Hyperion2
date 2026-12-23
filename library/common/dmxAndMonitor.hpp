#pragma once
#include "hyperion.hpp"

template <class T_DMX_COLOR = Monochrome, class T_INPUT_COLOR = Monochrome>
void DMXAndMonitor(Hyperion *hyp, ControlHubInput<T_INPUT_COLOR> *input, int size, Combine *dmxCombine, int startChannel, PixelMapPtr pixelMap, float monitorDotSize = 0.01, LUT *lut = nullptr, const char *fixtureName="Unknown-fixture")
{
    auto clone = new Slicer(
        {
            {0, size * int(sizeof(T_INPUT_COLOR)), true},
            {0, size * int(sizeof(T_INPUT_COLOR)), false},
        });
    
    hyp->createChain(input, clone);

    hyp->createChain(
        clone->getSlice(0),
        new ColorConverter<T_INPUT_COLOR, T_DMX_COLOR>(lut),
        dmxCombine->atDmxChannel(startChannel)
    );

    hyp->createChain(
        clone->getSlice(1),
        new ColorConverter<T_INPUT_COLOR, RGB>(),
        new MonitorOutput(&hyp->webServer, pixelMap, nullptr,  60, monitorDotSize)
    );

    static const char *TAG = "DmxAndMonitor";
    Log::info(TAG,"Initializing %s input. Set fixture to %d channel mode", fixtureName, (int)sizeof(T_DMX_COLOR));
    for (int i = 0; i < size; i++)
    {
        Log::info(TAG,"%s %d on dmx channel %d", fixtureName, i, startChannel + i * sizeof(T_DMX_COLOR));
    }
}