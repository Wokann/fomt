#ifndef RGB5_BLEND_WEIGHTS_H
#define RGB5_BLEND_WEIGHTS_H

#include "prelude.h"

// The ARM bank mixer reads only these ten bits. Each stored factor is
// one less than its actual weight (1..32); channels are divided by 32.
struct Rgb5BlendWeights {
    u32 first : 5;
    u32 second : 5;
};


#endif // RGB5_BLEND_WEIGHTS_H
