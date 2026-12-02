#pragma once

#include "switch.hpp"
#include "utils.hpp"
#include <algorithm>
#include <cstring>

/*
example usage

    auto fallbackSwitch = new Fallback(2);
    
    hyp.createChain(fallbackSwitch, new ColorConverter<RGB,GRB>(NeopixelLut), new NeopixelOutput(1 + i)); 
    hyp.createChain(new UDPInput(9611 + i), fallbackSwitch->getReceiver(0));
    hyp.createChain(new PatternInput<RGB>(sizes[i], new GlowPulsePattern()), fallbackSwitch->getReceiver(1));

The chain processing the output of the fallback must de defined first,
because it evaluate the fallback logic, and determines which of the inout pipelines
will be processed in this run.

TODO: make this more flexible.
*/

class Fallback final : public Switch
{
public:
    Fallback(int size, int timeout = 500) : Switch(size)
    {
        this->switchFunc = [this, timeout]()
        {
            int index = 0;
            for (auto &recv : inReceivers)
            {
                if (Utils::millis() - recv->lastSignal < timeout)
                    return index;

                index++;
            }
            // return (int)inReceivers.size() - 1;
            return -1;
        };
    }
};
