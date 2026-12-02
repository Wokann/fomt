#pragma implementation "farm_map_screen.hh"
#include "farm_map_screen.hh"

#include "utility/container_algorithms.hh"

inline FarmMapScreenMarkers::~FarmMapScreenMarkers()
{
    destroy_ptrs(first, last);
    if (first != nullptr)
        free(first);
}
